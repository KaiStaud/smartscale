/*
 * MutableFramebufferView.hpp
 * Created on: 2026-11-19
 * A view on a framebuffer to access the memory of an embedded display.
 * View is only valid during lifetime of its framebuffer.
 */
#pragma once
#include <cstdint>
#include <optional>

#include "framebuffer_config.hpp"
namespace smartscale {
using Row = std::uint8_t[STRIDE];

enum class FramebufferError {
  kOk = 0,
  kOutOfBounds = 1,
};

class MutableFramebufferView {
 public:
  MutableFramebufferView(Row* data, int width, int height);

  /*
   * @brief Set the pixel at (x,y) to the given value.
   * @param x The x coordinate of the pixel to set.
   * @param y The y coordinate of the pixel to set.
   * @param value The value to set the pixel to (true = black, false = white).
   * @return FramebufferError::kOk if successful, FramebufferError::kOutOfBounds
   * if (x,y) is out of bounds.
   */
  FramebufferError setPixel(int x, int y, bool value);

  /*
   * @brief Get the pixel at (x,y).
   * @param x The x coordinate of the pixel to get.
   * @param y The y coordinate of the pixel to get.
   * @return value The value of the pixel (true = black, false = white).
   */
  std::optional<bool> getPixel(int x, int y);

  /*
   * @brief Return a view of the framebuffer.
   * @return object of framebufferview
   */
  MutableFramebufferView view();

 private:
  Row* pixels_;  // Pointers to the each row
  int width_;    // in pixels (only for validation)
  int height_;   // in pixels (only for validation)
};
}  // namespace smartscale
