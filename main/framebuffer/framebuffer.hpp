/*
 * framebuffer.hpp
 * Created on: 2024-06-05
 * Class to manage memory for a framebuffer.
 */
#pragma once
#include <array>
#include <cstdint>

#include "FramebufferView.hpp"
#include "MutableFramebufferView.hpp"
#include "framebuffer_config.hpp"

namespace smartscale {

class Framebuffer {
 public:
  // readonly view of the framebuffer
  const FramebufferView view() const {
    return FramebufferView(framebuffer_.data(), FRAMEBUFFER_WIDTH,
                           FRAMEBUFFER_HEIGHT);
  }

  // mutable view of the framebuffers own memory.
  MutableFramebufferView view() {
    return MutableFramebufferView{framebuffer_.data(), FRAMEBUFFER_WIDTH,
                                  FRAMEBUFFER_HEIGHT};
  }

 private:
  // one byte holds eight neighboring pixels.
  // bytes and pixels are left-aligned (-> first pixel ist the MSB)
  // Framebuffer is initialized to zero (all pixels are white on power-up)
  // We use a onedimension array because u8g2 requires it.
  std::array<uint8_t, FRAMEBUFFER_SIZE> framebuffer_{};
};
}  // namespace smartscale
