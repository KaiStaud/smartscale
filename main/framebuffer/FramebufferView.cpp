#include "FramebufferView.hpp"

#include "framebuffer_config.hpp"
namespace smartscale {
// ToDO/Refactor: Remove get_pixel from MutableFramebufferView?
std::optional<bool> FramebufferView::get_pixel(const int x, const int y) const {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return std::nullopt;
  }

  auto& byte = pixels_[y][x / 8];
  const int bit = 7 - (x % 8);
  const auto mask = static_cast<std::uint8_t>(1u << bit);

  return byte & mask;
}

int FramebufferView::width() const { return width_; }

int FramebufferView::height() const { return height_; }

std::size_t FramebufferView::stride_bytes() const { return STRIDE; }

std::span<const std::uint8_t> FramebufferView::row(int y) const {
  if ((y < 0) || (y >= height_)) {
    return {};
  }
  return std::span(pixels_[y]);
}
}  // namespace smartscale
