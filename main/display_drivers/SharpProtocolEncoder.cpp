#include "SharpProtocolEncoder.hpp"

#include <functional>

namespace smartscale::display_drivers {
namespace {
constexpr std::uint8_t kUpdate = 0x01;
constexpr std::uint8_t kVcomHigh = 0x02;
constexpr std::uint8_t kClear = 0x04;

std::uint8_t command(std::uint8_t mode, bool vcom_high) {
  return mode | (vcom_high ? kVcomHigh : 0);
}

std::uint8_t encodePixels(std::uint8_t byte) {
  // Leftmost pixel moves from bit 7 to bit 0 for LSB-first transmission.
  byte = static_cast<std::uint8_t>((byte >> 4) | (byte << 4));
  byte = static_cast<std::uint8_t>(((byte & 0xCC) >> 2) | ((byte & 0x33) << 2));
  byte = static_cast<std::uint8_t>(((byte & 0xAA) >> 1) | ((byte & 0x55) << 1));
  // Panel pixel data uses 1 for white and 0 for black.
  return static_cast<std::uint8_t>(~byte);
}
}  // namespace

SharpProtocolEncoder::Result SharpProtocolEncoder::encodeFrame(
    FramebufferView frame, bool vcom_high, std::span<std::uint8_t> output) {
  if (frame.width() != kWidth || frame.height() != kHeight ||
      frame.stride_bytes() != kRowBytes) {
    return Result::kInvalidFrame;
  }
  if (output.size() < kFrameBytes) {
    return Result::kInsufficientCapacity;
  }

  const std::less<const std::uint8_t*> before;
  const auto* output_end = output.data() + kFrameBytes;
  for (int y = 0; y < kHeight; ++y) {
    const auto row = frame.row(y);
    if (before(output.data(), row.data() + row.size()) &&
        before(row.data(), output_end)) {
      return Result::kOverlappingBuffers;
    }
  }

  std::size_t next = 0;
  output[next++] = command(kUpdate, vcom_high);
  for (int y = 0; y < kHeight; ++y) {
    output[next++] = static_cast<std::uint8_t>(y + 1);
    for (const auto byte : frame.row(y)) {
      output[next++] = encodePixels(byte);
    }
    output[next++] = 0;  // Eight dummy clocks after each row.
  }
  output[next] = 0;  // The final row needs sixteen dummy clocks in total.
  return Result::kOk;
}

std::array<std::uint8_t, 2> SharpProtocolEncoder::encodeHold(bool vcom_high) {
  return {command(0, vcom_high), 0};
}

std::array<std::uint8_t, 2> SharpProtocolEncoder::encodeClear(bool vcom_high) {
  return {command(kClear, vcom_high), 0};
}

}  // namespace smartscale::display_drivers
