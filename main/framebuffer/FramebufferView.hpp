#pragma once
#include <cstdint>
#include <optional>
#include <span>

#include "framebuffer_config.hpp"
/*
 * FramebufferView.hpp
 * Created on: 2026-11-20
 * Readonly view of framebuffer. Only valid during lifetime of framebuffer!
 */

namespace smartscale {
class FramebufferView {
 public:
  /*
   * @brief: get a single byte at (x,y)
   * @param: x coordinate (left to right up)
   * @param: y coordinate (top to bottom up)
   * @return: set/reset pixel. nullopt if out-of-bounds.
   */
  std::optional<bool> get_pixel(const int x, const int y) const;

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
  std::span<const std::uint8_t> row(int y) const;

 private:
  friend class Framebuffer;  // Allow Framebuffer to use the constructor
  using Row = std::uint8_t[STRIDE];

  explicit FramebufferView(const Row* data, int width, int height)
      : pixels_(data), width_(width), height_(height) {}

  const Row* pixels_;  // Pointers to the each row
  const int width_;    // Width of display (in pixel)
  const int height_;   // height of display (in pixel)
};

}  // namespace smartscale
