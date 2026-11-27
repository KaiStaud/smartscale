#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>

#include "IDisplay.hpp"
#include "driver/spi_master.h"
#include "esp_timer.h"

namespace smartscale::display_drivers {

// Serial VCOM (EXTMODE low), for an awake prototype. The caller owns the
// initialized DMA-enabled SPI bus and keeps it alive through destruction.
// Call from application task context, after all callers have stopped when
// destroying. Keep the timer task and SPI bus available through destruction.
class SharpMemoryLcd final : public IDisplay {
 public:
  SharpMemoryLcd(spi_host_device_t host, int chip_select_gpio);
  ~SharpMemoryLcd() override;
  SharpMemoryLcd(const SharpMemoryLcd&) = delete;
  SharpMemoryLcd& operator=(const SharpMemoryLcd&) = delete;

  // The caller must provide a powered, ready breakout before initialization.
  DisplayError initialize() override;
  DisplayError present(FramebufferView view) override;

 private:
  static void onVcomTimer(void* context);
  esp_err_t transmit(std::size_t byte_count);
  esp_err_t transmitCommand(const std::array<std::uint8_t, 2>& command);
  void releaseSpi();

  const spi_host_device_t host_;
  const int chip_select_gpio_;
  std::mutex mutex_;
  spi_device_handle_t device_ = nullptr;
  esp_timer_handle_t vcom_timer_ = nullptr;
  std::uint8_t* output_ = nullptr;
  std::int64_t last_inversion_us_ = 0;
  bool vcom_high_ = false;
};

}  // namespace smartscale::display_drivers
