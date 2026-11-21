#include "framebuffer/framebuffer.hpp"

#include <catch2/catch_test_macros.hpp>
#include <cstdint>

#include "framebuffer/framebuffer_config.hpp"

using smartscale::Framebuffer;
using smartscale::FramebufferError;

TEST_CASE("A set pixel can be read", "[framebuffer]") {
  Framebuffer framebuffer;
  auto view = framebuffer.view();

  REQUIRE(view.setPixel(0, 0, true) == FramebufferError::kOk);
  const auto pixel = view.getPixel(0, 0);
  REQUIRE(pixel.has_value());
  CHECK(pixel.value());
}

TEST_CASE("Clearing a pixel preserves its neighbor", "[framebuffer]") {
  Framebuffer framebuffer;
  auto view = framebuffer.view();

  REQUIRE(view.setPixel(0, 0, true) == FramebufferError::kOk);
  REQUIRE(view.setPixel(1, 0, true) == FramebufferError::kOk);
  const auto neighbor_before = view.getPixel(1, 0);
  REQUIRE(neighbor_before.has_value());
  CHECK(neighbor_before.value());

  REQUIRE(view.setPixel(0, 0, false) == FramebufferError::kOk);
  const auto cleared_pixel = view.getPixel(0, 0);
  REQUIRE(cleared_pixel.has_value());
  CHECK_FALSE(cleared_pixel.value());

  const auto neighbor_after = view.getPixel(1, 0);
  REQUIRE(neighbor_after.has_value());
  CHECK(neighbor_after.value());
}

TEST_CASE("Out-of-bounds pixel accesses are rejected", "[framebuffer]") {
  Framebuffer framebuffer;
  auto view = framebuffer.view();

  CHECK_FALSE(view.getPixel(-1, -1).has_value());
  CHECK(view.setPixel(-1, 0, true) == FramebufferError::kOutOfBounds);
  CHECK(view.setPixel(0, -1, false) == FramebufferError::kOutOfBounds);
  CHECK(view.setPixel(smartscale::FRAMEBUFFER_WIDTH, 0, true) ==
        FramebufferError::kOutOfBounds);
}

TEST_CASE("Read-only rows store pixels MSB-first", "[framebuffer]") {
  Framebuffer framebuffer;
  auto view = framebuffer.view();
  const Framebuffer& read_only_framebuffer = framebuffer;
  const auto read_only_view = read_only_framebuffer.view();

  REQUIRE(view.setPixel(0, 1, true) == FramebufferError::kOk);
  REQUIRE(view.setPixel(6, 1, true) == FramebufferError::kOk);
  REQUIRE(view.setPixel(7, 1, true) == FramebufferError::kOk);

  const auto row = read_only_view.row(1);
  REQUIRE_FALSE(row.empty());
  CHECK(row[0] == std::uint8_t{0x83});
}

TEST("Present invalid frame before init", "[Displaydriver]") {
  // TODO: Check display()==NotInitialized
}

TEST("Present valid frame before init", "[Displaydriver]") {
  // TODO: Check display()==NotInitialized
}

TEST("Present invalid frame", "[Displaydriver]") {
  // TODO: Check display()==InvalidArgument
}

TEST("Present valid frame", "[Displaydriver]") {
  // TODO: Check display()==kOk
}
