/*
 * MutableFramebufferView.hpp
 * Created on: 2026-11-19
 * A view on a framebuffer to access the memory of an embedded display.
 * View is only valid during lifetime of its framebuffer.
 */
#pragma once
#include <cstdint>
#include <optional>
#include <span>

#include "framebuffer_config.hpp"
namespace smartscale {

enum class FramebufferError {
  kOk = 0,
  kOutOfBounds = 1,
};

class MutableFramebufferView {
 public:
  MutableFramebufferView(uint8_t* data, int width, int height);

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
   * @brief Set a packed row at y.
   * @param y The row to write.
   * @param y The y coordinate of the pixel to get.
   * @return FramebufferError::outOfBounds if span is wider than Stride
   or y zero or larger than display height.
   No bytes are copied if span is invalid.
   */

  FramebufferError setRow(int y, std::span<const std::uint8_t> row);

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

  /**
   * @ brief: Pointer to the first byte
   **/

  /*
   * @brief: Returns the width of the view (may not be equal of display size!)
   * @return: width in pixels
   */
  int width() const;

  /*
   * @brief: Returns the height of the view (may not be equal of display size!)
   * @return: height in pixels
   */
  int height() const;

  /*
   * @brief: Number of bytes in one row
   * @return: width in bytes
   */
  std::size_t stride_bytes() const;

  /*
   * @brief: All bytes of one row
   * @param: row number
   * @return: span of rows bytes
   */
  uint8_t* getFrameBufferStart();

 private:
  uint8_t* pixels_;  // Pointers to the each row
  int width_;        // in pixels (only for validation)
  int height_;       // in pixels (only for validation)
};
}  // namespace smartscale
