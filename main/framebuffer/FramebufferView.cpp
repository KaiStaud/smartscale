#include "FramebufferView.hpp"

#include "framebuffer_config.hpp"
namespace smartscale {
// ToDO/Refactor: Remove get_pixel from MutableFramebufferView?
std::optional<bool> FramebufferView::get_pixel(const int x, const int y) const {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return std::nullopt;
  }

  // Each row contains 50 bytes. Eight bits are combined into one byte
  auto& byte = pixels_[x / 8 + y * STRIDE];
  const int bit = 7 - (x % 8);
  const auto mask = static_cast<std::uint8_t>(1u << bit);

  return byte & mask;
}

int FramebufferView::width() const { return width_; }

int FramebufferView::height() const { return height_; }

std::size_t FramebufferView::stride_bytes() const { return width_ / 8; }

std::span<const std::uint8_t> FramebufferView::row(int y) const {
  if ((y < 0) || (y >= height_)) {
    return {};
  }

  // Copy the next bytes [y*50] bytes from pixels_ into a span and return it
  const auto stride = stride_bytes();
  return std::span<const std::uint8_t>{pixels_ + y * stride, stride};
}
}  // namespace smartscale
