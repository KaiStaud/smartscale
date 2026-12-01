#include <sys/wait.h>
#include <unistd.h>

#include <catch2/catch_test_macros.hpp>
#include <csignal>
#include <type_traits>

#include "framebuffer/framebuffer.hpp"
#include "framebuffer/framebuffer_config.hpp"
#include "graphics/U8g2Context.hpp"

extern "C" {
#include <u8g2.h>
}

using smartscale::Framebuffer;
using smartscale::graphics::U8g2Context;

TEST_CASE("check move and copy", "[Graphics]") {
  // CTX 07+08: check that copy and move do not compile
  static_assert(!std::is_copy_constructible_v<U8g2Context>);
  static_assert(!std::is_copy_assignable_v<U8g2Context>);

  static_assert(!std::is_move_constructible_v<U8g2Context>);
  static_assert(!std::is_move_assignable_v<U8g2Context>);
}

TEST_CASE("draw with u8g2", "[Graphics]") {
  smartscale::Framebuffer buf;
  smartscale::MutableFramebufferView view = buf.view();
  auto* data = view.getFrameBufferStart();
  std::fill_n(data, smartscale::FRAMEBUFFER_SIZE, 0xA5);

  {
    U8g2Context u8g2_context(view);
    u8g2_t* ptr = u8g2_context.context();
    // CTX 01: context does not return null-ptr
    REQUIRE(ptr != nullptr);
    // CTX 02: address is identical when context() is called multiple times
    REQUIRE(ptr == u8g2_context.context());
    // CTX 03: u8g2 buffer address = context()
    REQUIRE(view.getFrameBufferStart() == u8g2_GetBufferPtr(ptr));
    // CTX 04:  u8g2 display geometry identical to framebuffer_config.h
    REQUIRE(u8g2_GetDisplayHeight(ptr) == smartscale::FRAMEBUFFER_HEIGHT);
    REQUIRE(u8g2_GetDisplayWidth(ptr) == smartscale::FRAMEBUFFER_WIDTH);
    // CTX 05: u8g2 framebuffer size = FRAMEBUFFER_SIZE
    REQUIRE(u8g2_GetBufferSize(ptr) == smartscale::FRAMEBUFFER_SIZE);
    // CTX10: u8g2 rendert korrekt
    u8g2_SetDrawColor(ptr, 1);
    u8g2_DrawPixel(ptr, 0, 0);
    // Check construction
    REQUIRE(std::all_of(data, data + smartscale::FRAMEBUFFER_SIZE,
                        [](auto byte) { return byte == 0xA5; }));
  }
  // CTX 06,09: construction/destruction do not change framebuffer
  // Check construction
  REQUIRE(std::all_of(data, data + smartscale::FRAMEBUFFER_SIZE,
                      [](auto byte) { return byte == 0xA5; }));
}
