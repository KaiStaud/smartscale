#include <optional>

#include "display_drivers/SharpMemoryLcd.hpp"
#include "display_drivers/SharpProtocolEncoder.hpp"
#include "esp_err.h"
#include "esp_log.h"
#include "framebuffer/MutableFramebufferView.hpp"
#include "framebuffer/framebuffer.hpp"
#include "graphics/U8g2Context.hpp"

extern "C" {
#include "u8g2.h"
}
namespace {
constexpr char kTag[] = "smartscale";
constexpr spi_host_device_t kSpiHost = SPI2_HOST;
constexpr int kMosiGpio = 35;      // Feather MO
constexpr int kSckGpio = 36;       // Feather SCK
constexpr int kMisoGpio = 37;      // Feather MI (shared bus input)
constexpr int kDisplayCsGpio = 8;  // Feather A5
}  // namespace

extern "C" void app_main() {
  spi_bus_config_t bus{};
  bus.mosi_io_num = kMosiGpio;
  bus.miso_io_num = kMisoGpio;
  bus.sclk_io_num = kSckGpio;
  bus.quadwp_io_num = -1;
  bus.quadhd_io_num = -1;
  bus.data4_io_num = -1;
  bus.data5_io_num = -1;
  bus.data6_io_num = -1;
  bus.data7_io_num = -1;
  bus.max_transfer_sz =
      smartscale::display_drivers::SharpProtocolEncoder::kFrameBytes;

  const auto error = spi_bus_initialize(kSpiHost, &bus, SPI_DMA_CH_AUTO);
  if (error != ESP_OK) {
    ESP_LOGE(kTag, "SPI bus initialization failed: %s", esp_err_to_name(error));
    return;
  }

  // Keep the display device and its VCOM timer alive after app_main returns.
  static std::optional<smartscale::display_drivers::SharpMemoryLcd> display;
  display.emplace(kSpiHost, kDisplayCsGpio);
  if (display->initialize() != smartscale::DisplayError::kOk) {
    ESP_LOGE(kTag, "Sharp display initialization failed");
    display.reset();
    const auto free_error = spi_bus_free(kSpiHost);
    if (free_error != ESP_OK) {
      ESP_LOGE(kTag, "SPI bus release failed: %s", esp_err_to_name(free_error));
    }
    return;
  }

  static smartscale::Framebuffer buf;
  smartscale::MutableFramebufferView view = buf.view();
  smartscale::graphics::U8g2Context u8g2_context(view);
  u8g2_t* u8g2_display = u8g2_context.context();  // u8g2 memory area
  u8g2_DrawPixel(u8g2_display, 150, 150);
  u8g2_DrawPixel(u8g2_display, 399, 0);
  u8g2_DrawPixel(u8g2_display, 0, 239);
  u8g2_DrawPixel(u8g2_display, 399, 239);
  u8g2_DrawBox(u8g2_display, 100, 100, 40, 40);

  const auto& completed_framebuffer = buf;
  if (display->present(completed_framebuffer.view()) !=
      smartscale::DisplayError::kOk) {
    ESP_LOGE(kTag, "Sharp display frame transfer failed");
  }
}
