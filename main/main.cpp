#include <optional>

#include "display_drivers/SharpMemoryLcd.hpp"
#include "display_drivers/SharpProtocolEncoder.hpp"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "framebuffer/MutableFramebufferView.hpp"
#include "framebuffer/framebuffer.hpp"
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

void drawTestPattern(smartscale::MutableFramebufferView framebuffer) {
  for (int y = 0; y < smartscale::FRAMEBUFFER_HEIGHT; ++y) {
    for (int x = 0; x < smartscale::FRAMEBUFFER_WIDTH; ++x) {
      const bool border = x < 4 || x >= smartscale::FRAMEBUFFER_WIDTH - 4 ||
                          y < 4 || y >= smartscale::FRAMEBUFFER_HEIGHT - 4;
      const bool diagonal =
          x == y || x == smartscale::FRAMEBUFFER_WIDTH - y - 1;
      const bool checkerboard = ((x / 16) + (y / 16)) % 2 == 0;
      framebuffer.setPixel(x, y, border || diagonal || checkerboard);
    }
  }
}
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

  // The framebuffer occupies 400 / 8 * 240 = 12,000 bytes. Keep it out of
  // the limited app_main task stack.
  /*
  static smartscale::Framebuffer framebuffer;
  drawTestPattern(framebuffer.view());
  const auto& completed_framebuffer = framebuffer;
  if (display->present(completed_framebuffer.view()) !=
      smartscale::DisplayError::kOk) {
    ESP_LOGE(kTag, "Sharp display frame transfer failed");
  }
  */
  u8g2_t u8g2_display{};  // u8g2 memory area
  static smartscale::Framebuffer buf;
  smartscale::MutableFramebufferView view = buf.view();
  u8g2_SetupDisplay(&u8g2_display, u8x8_d_ls027b7dh01_400x240, u8x8_cad_001,
                    u8x8_dummy_cb, u8x8_dummy_cb);
  u8g2_SetupBuffer(&u8g2_display, view.getFrameBufferStart(), 240 / 8,
                   u8g2_ll_hvline_horizontal_right_lsb, U8G2_R0);
  u8g2_ClearBuffer(&u8g2_display);
  // u8g2_SetBufferPtr();
  //   u8g2_GetBufferPtr();
  //   u8g2_GetBufferSize();
  u8g2_DrawPixel(&u8g2_display, 150, 150);
  u8g2_DrawPixel(&u8g2_display, 399, 0);
  u8g2_DrawPixel(&u8g2_display, 0, 239);
  u8g2_DrawPixel(&u8g2_display, 399, 239);
  u8g2_DrawBox(&u8g2_display, 100, 100, 40, 40);

  const auto& completed_framebuffer = buf;
  if (display->present(completed_framebuffer.view()) !=
      smartscale::DisplayError::kOk) {
    ESP_LOGE(kTag, "Sharp display frame transfer failed");
  }
}
