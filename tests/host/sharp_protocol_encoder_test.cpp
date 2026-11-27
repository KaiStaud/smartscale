#include <algorithm>
#include <array>
#include <catch2/catch_test_macros.hpp>
#include <new>
#include <utility>

#include "display_drivers/SharpProtocolEncoder.hpp"
#include "framebuffer/framebuffer.hpp"

using smartscale::Framebuffer;
using smartscale::FramebufferError;
using smartscale::display_drivers::SharpProtocolEncoder;

TEST_CASE(
    "Sharp update frames address all 240 lines and terminate the last line",
    "[sharp]") {
  const Framebuffer white;
  std::array<std::uint8_t, 12483> output;
  output.fill(0xA5);

  REQUIRE(SharpProtocolEncoder::encodeFrame(white.view(), false, output) ==
          SharpProtocolEncoder::Result::kOk);
  CHECK(output[0] == 0x01);
  for (std::size_t y = 0; y < 240; ++y) {
    const auto offset = 1 + y * 52;
    CHECK(output[offset] == y + 1);
    CHECK(std::ranges::all_of(std::span(output).subspan(offset + 1, 50),
                              [](auto byte) { return byte == 0xFF; }));
    CHECK(output[offset + 51] == 0);
  }
  CHECK(output[12481] == 0);
  CHECK(output[12482] == 0xA5);
}

TEST_CASE("Sharp update converts MSB-first black bits to LSB-first white bits",
          "[sharp]") {
  Framebuffer framebuffer;
  auto pixels = framebuffer.view();
  std::array<std::uint8_t, 50> black;
  black.fill(0xFF);
  for (int y = 0; y < 240; ++y) {
    REQUIRE(pixels.setRow(y, black) == FramebufferError::kOk);
  }
  std::array<std::uint8_t, 12482> output;
  REQUIRE(SharpProtocolEncoder::encodeFrame(std::as_const(framebuffer).view(),
                                            true, output) ==
          SharpProtocolEncoder::Result::kOk);
  CHECK(output[0] == 0x03);
  for (std::size_t y = 0; y < 240; ++y) {
    CHECK(std::ranges::all_of(std::span(output).subspan(2 + y * 52, 50),
                              [](auto byte) { return byte == 0; }));
  }

  std::array<std::uint8_t, 50> asymmetric{};
  asymmetric[0] = 0x83;
  asymmetric[1] = 0x80;
  asymmetric[49] = 0x01;
  REQUIRE(pixels.setRow(239, asymmetric) == FramebufferError::kOk);
  const auto source = std::as_const(framebuffer).view();
  REQUIRE(SharpProtocolEncoder::encodeFrame(source, false, output) ==
          SharpProtocolEncoder::Result::kOk);
  CHECK(output[12429] == 0xF0);
  CHECK(output[12430] == 0x3E);
  CHECK(output[12431] == 0xFE);
  CHECK(output[12479] == 0x7F);
  CHECK(std::ranges::equal(source.row(239), asymmetric));
}

TEST_CASE("Sharp encoder leaves an undersized output untouched", "[sharp]") {
  const Framebuffer framebuffer;
  std::array<std::uint8_t, 12481> output;
  output.fill(0xA5);

  CHECK(SharpProtocolEncoder::encodeFrame(framebuffer.view(), false, {}) ==
        SharpProtocolEncoder::Result::kInsufficientCapacity);
  CHECK(SharpProtocolEncoder::encodeFrame(framebuffer.view(), false, output) ==
        SharpProtocolEncoder::Result::kInsufficientCapacity);
  CHECK(std::ranges::all_of(output, [](auto byte) { return byte == 0xA5; }));
}

TEST_CASE("Sharp encoder leaves overlapping buffers untouched", "[sharp]") {
  // Back the framebuffer with an array large enough to also hold an update.
  alignas(Framebuffer) std::uint8_t storage[12482];
  std::ranges::fill(storage, 0xA5);
  const auto* framebuffer = new (storage) Framebuffer{};
  std::array<std::uint8_t, 12482> original;
  std::ranges::copy(storage, original.begin());

  CHECK(
      SharpProtocolEncoder::encodeFrame(framebuffer->view(), false, storage) ==
      SharpProtocolEncoder::Result::kOverlappingBuffers);
  CHECK(std::ranges::equal(storage, original));
}

TEST_CASE("Sharp hold and clear commands include both VCOM states", "[sharp]") {
  const std::array<std::uint8_t, 2> hold_low{0x00, 0x00};
  const std::array<std::uint8_t, 2> hold_high{0x02, 0x00};
  const std::array<std::uint8_t, 2> clear_low{0x04, 0x00};
  const std::array<std::uint8_t, 2> clear_high{0x06, 0x00};
  CHECK(SharpProtocolEncoder::encodeHold(false) == hold_low);
  CHECK(SharpProtocolEncoder::encodeHold(true) == hold_high);
  CHECK(SharpProtocolEncoder::encodeClear(false) == clear_low);
  CHECK(SharpProtocolEncoder::encodeClear(true) == clear_high);
}
