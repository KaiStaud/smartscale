#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "framebuffer/GenericFramebufferView.hpp"

namespace smartscale::display_drivers {

// LS027B7DH01, Sharp LCP-2110015A, sections 6-5 and 6-6.
// All output bytes are intended for LSB-first transmission.
class SharpProtocolEncoder {
 public:
  static constexpr int kWidth = 400;
  static constexpr int kHeight = 240;
  static constexpr std::size_t kRowBytes = kWidth / 8;
  static constexpr std::size_t kFrameBytes = 2 + kHeight * (kRowBytes + 2);

  enum class Result {
    kOk,
    kInvalidFrame,
    kInsufficientCapacity,
    kOverlappingBuffers,
  };

  // Borrows both buffers for this call. On success writes exactly kFrameBytes.
  // On error the output is unchanged. The source must be a live view.
  static Result encodeFrame(FramebufferView frame, bool vcom_high,
                            std::span<std::uint8_t> output);

  static std::array<std::uint8_t, 2> encodeHold(bool vcom_high);
  static std::array<std::uint8_t, 2> encodeClear(bool vcom_high);
};

}  // namespace smartscale::display_drivers
