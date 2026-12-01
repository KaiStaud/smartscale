
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <type_traits>

#include "framebuffer/framebuffer.hpp"
#include "framebuffer/framebuffer_config.hpp"
#include "graphics/U8g2Context.hpp"

extern "C" {
#include <u8g2.h>
}

using namespace smartscale;
using smartscale::graphics::U8g2Context;

// CTX-07: Copy operations are prohibited.
static_assert(!std::is_copy_constructible_v<U8g2Context>);
static_assert(!std::is_copy_assignable_v<U8g2Context>);

// CTX-08: Move operations are prohibited.
static_assert(!std::is_move_constructible_v<U8g2Context>);
static_assert(!std::is_move_assignable_v<U8g2Context>);

TEST_CASE("CTX-01/05: Context initialization", "[Graphics]") {
  Framebuffer buf;
  auto view = buf.view();

  U8g2Context context{view};
  auto* ptr = context.context();

  // CTX-01: Valid context pointer.
  REQUIRE(ptr != nullptr);

  // CTX-02: Stable context address.
  REQUIRE(ptr == context.context());

  // CTX-03: External framebuffer binding.
  REQUIRE(u8g2_GetBufferPtr(ptr) == view.getFrameBufferStart());

  // CTX-04: Display geometry.
  REQUIRE(u8g2_GetDisplayWidth(ptr) == FRAMEBUFFER_WIDTH);
  REQUIRE(u8g2_GetDisplayHeight(ptr) == FRAMEBUFFER_HEIGHT);

  // CTX-05: Framebuffer size.
  REQUIRE(u8g2_GetBufferSize(ptr) == FRAMEBUFFER_SIZE);
}

TEST_CASE("CTX-06: Preserve framebuffer contents", "[Graphics]") {
  Framebuffer buf;
  auto view = buf.view();
  auto* data = view.getFrameBufferStart();

  std::fill_n(data, FRAMEBUFFER_SIZE, 0xA5);

  {
    U8g2Context context{view};

    // Check construction.
    REQUIRE(std::all_of(data, data + FRAMEBUFFER_SIZE,
                        [](auto byte) { return byte == 0xA5; }));
  }

  // Check destruction.
  REQUIRE(std::all_of(data, data + FRAMEBUFFER_SIZE,
                      [](auto byte) { return byte == 0xA5; }));
}

TEST_CASE("CTX-09: Temporary framebuffer view", "[Graphics]") {
  Framebuffer buf;

  U8g2Context context{buf.view()};

  u8g2_SetDrawColor(context.context(), 1);
  u8g2_DrawPixel(context.context(), 0, 0);

  REQUIRE(buf.view().getPixel(0, 0) == true);
}

TEST_CASE("CTX-10: MSB-first rendering", "[Graphics]") {
  const auto [x, y] = GENERATE(
      table<int, int>({{0, 0},
                       {7, 0},
                       {8, 0},
                       {0, 1},
                       {8, 1},
                       {256, 0},
                       {FRAMEBUFFER_WIDTH - 1, 0},
                       {0, FRAMEBUFFER_HEIGHT - 1},
                       {FRAMEBUFFER_WIDTH - 1, FRAMEBUFFER_HEIGHT - 1}}));

  CAPTURE(x, y);

  Framebuffer buf;
  auto view = buf.view();
  U8g2Context context{view};

  auto* ptr = context.context();
  auto* data = view.getFrameBufferStart();

  const auto index = y * STRIDE + x / 8;
  const auto mask = static_cast<uint8_t>(0x80u >> (x % 8));

  // Draw black pixel.
  u8g2_SetDrawColor(ptr, 1);
  u8g2_DrawPixel(ptr, x, y);

  REQUIRE(data[index] == mask);

  // Verify that no other byte was modified.
  for (int i = 0; i < FRAMEBUFFER_SIZE; ++i) {
    if (i != index) {
      REQUIRE(data[i] == 0);
    }
  }

  // Draw white pixel.
  u8g2_SetDrawColor(ptr, 0);
  u8g2_DrawPixel(ptr, x, y);

  REQUIRE(std::all_of(data, data + FRAMEBUFFER_SIZE,
                      [](auto byte) { return byte == 0; }));
}
