#include "SharpMemoryLcd.hpp"

#include <algorithm>
#include <cstdlib>
#include <span>

#include "SharpProtocolEncoder.hpp"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "framebuffer/framebuffer_config.hpp"
#include "freertos/FreeRTOS.h"

namespace smartscale::display_drivers {
namespace {
constexpr char kTag[] = "SharpMemoryLcd";
// One inversion every 250 ms, or 2 Hz for a complete VCOM cycle.
constexpr std::int64_t kVcomIntervalUs = 250'000;
constexpr std::uint64_t kVcomCheckUs = 25'000;
constexpr int kClockHz = 1'000'000;
constexpr std::size_t kDmaBytes =
    (SharpProtocolEncoder::kFrameBytes + 3) & ~std::size_t{3};

static_assert(smartscale::FRAMEBUFFER_WIDTH == SharpProtocolEncoder::kWidth);
static_assert(smartscale::FRAMEBUFFER_HEIGHT == SharpProtocolEncoder::kHeight);
}  // namespace

SharpMemoryLcd::SharpMemoryLcd(spi_host_device_t host, int chip_select_gpio)
    : host_(host), chip_select_gpio_(chip_select_gpio) {}

SharpMemoryLcd::~SharpMemoryLcd() {
  // A callback must finish before its SPI handle or context is released.
  if (vcom_timer_ != nullptr) {
    ESP_ERROR_CHECK(esp_timer_stop_blocking(vcom_timer_, portMAX_DELAY));
    ESP_ERROR_CHECK(esp_timer_delete(vcom_timer_));
  }
  releaseSpi();
}

DisplayError SharpMemoryLcd::initialize() {
  const std::lock_guard lock(mutex_);
  if (device_ != nullptr) {
    return DisplayError::kOk;
  }
  if (chip_select_gpio_ < 0) {
    return DisplayError::kTransportError;
  }

  spi_device_interface_config_t config{};
  config.mode = 0;
  config.clock_speed_hz = kClockHz;
  // At 1 MHz these provide >=3 us setup and >=1 us hold (Sharp §6-3).
  config.cs_ena_pretrans = 4;
  config.cs_ena_posttrans = 2;
  config.spics_io_num = chip_select_gpio_;
  config.flags = SPI_DEVICE_POSITIVE_CS | SPI_DEVICE_HALFDUPLEX |
                 SPI_DEVICE_TXBIT_LSBFIRST | SPI_DEVICE_NO_DUMMY;
  config.queue_size = 1;
  if (spi_bus_add_device(host_, &config, &device_) != ESP_OK) {
    return DisplayError::kTransportError;
  }

  // ESP-IDF initializes its SPI master context when the first device is added.
  std::size_t max_transfer = 0;
  if (spi_bus_get_max_transaction_len(host_, &max_transfer) != ESP_OK ||
      max_transfer < SharpProtocolEncoder::kFrameBytes) {
    releaseSpi();
    return DisplayError::kTransportError;
  }

  output_ = static_cast<std::uint8_t*>(
      spi_bus_dma_memory_alloc(host_, kDmaBytes, MALLOC_CAP_INTERNAL));
  if (output_ == nullptr ||
      transmitCommand(SharpProtocolEncoder::encodeClear(false)) != ESP_OK) {
    releaseSpi();
    return DisplayError::kTransportError;
  }
  vcom_high_ = false;
  last_inversion_us_ = esp_timer_get_time();

  esp_timer_create_args_t timer{};
  timer.callback = onVcomTimer;
  timer.arg = this;
  timer.dispatch_method = ESP_TIMER_TASK;
  timer.name = "sharp_vcom";
  timer.skip_unhandled_events = true;
  if (esp_timer_create(&timer, &vcom_timer_) != ESP_OK) {
    releaseSpi();
    return DisplayError::kTransportError;
  }
  if (esp_timer_start_periodic(vcom_timer_, kVcomCheckUs) != ESP_OK) {
    ESP_ERROR_CHECK(esp_timer_delete(vcom_timer_));
    vcom_timer_ = nullptr;
    releaseSpi();
    return DisplayError::kTransportError;
  }
  return DisplayError::kOk;
}

DisplayError SharpMemoryLcd::present(FramebufferView view) {
  const std::lock_guard lock(mutex_);
  if (device_ == nullptr) {
    return DisplayError::kNotInitialized;
  }

  const std::span output(output_, SharpProtocolEncoder::kFrameBytes);
  const bool invert =
      esp_timer_get_time() - last_inversion_us_ >= kVcomIntervalUs;
  const bool next = invert ? !vcom_high_ : vcom_high_;
  if (SharpProtocolEncoder::encodeFrame(view, next, output) !=
      SharpProtocolEncoder::Result::kOk) {
    return DisplayError::kTransportError;
  }
  if (transmit(output.size()) != ESP_OK) {
    return DisplayError::kTransportError;
  }
  if (invert) {
    vcom_high_ = next;
    last_inversion_us_ = esp_timer_get_time();
  }
  return DisplayError::kOk;
}

void SharpMemoryLcd::onVcomTimer(void* context) {
  auto& display = *static_cast<SharpMemoryLcd*>(context);
  const std::unique_lock lock(display.mutex_, std::try_to_lock);
  if (!lock.owns_lock()) {
    return;  // A synchronous update is in progress. Try at the next tick.
  }

  if (esp_timer_get_time() - display.last_inversion_us_ < kVcomIntervalUs) {
    return;
  }
  const bool next = !display.vcom_high_;
  if (display.transmitCommand(SharpProtocolEncoder::encodeHold(next)) ==
      ESP_OK) {
    display.vcom_high_ = next;
    display.last_inversion_us_ = esp_timer_get_time();
  } else {
    ESP_LOGE(kTag, "VCOM transfer failed");
  }
}

esp_err_t SharpMemoryLcd::transmitCommand(
    const std::array<std::uint8_t, 2>& command) {
  std::ranges::copy(command, output_);
  return transmit(command.size());
}

esp_err_t SharpMemoryLcd::transmit(std::size_t byte_count) {
  spi_transaction_t transaction{};
  // ESP32-S3 internal DMA memory requires an aligned address. The wire
  // transfer has an exact byte count, including for two-byte commands.
  transaction.flags = SPI_TRANS_DMA_BUFFER_ALIGN_MANUAL;
  transaction.length = byte_count * 8;
  transaction.tx_buffer = output_;

  // Guarantee the minimum inactive SCS interval even between back-to-back
  // calls.
  esp_rom_delay_us(1);
  return spi_device_transmit(device_, &transaction);
}

void SharpMemoryLcd::releaseSpi() {
  if (device_ != nullptr) {
    ESP_ERROR_CHECK(spi_bus_remove_device(device_));
    device_ = nullptr;
  }
  std::free(output_);
  output_ = nullptr;
}

}  // namespace smartscale::display_drivers
