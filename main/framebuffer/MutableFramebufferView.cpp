#include "MutableFramebufferView.hpp"

#include <algorithm>
namespace smartscale {

MutableFramebufferView::MutableFramebufferView(Row* data, int width, int height)
    : pixels_(data), width_(width), height_(height) {}

FramebufferError MutableFramebufferView::setPixel(int x, int y, bool value) {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return FramebufferError::kOutOfBounds;
  }

  auto& byte = pixels_[y][x / 8];
  const int bit = 7 - (x % 8);
  const auto mask = static_cast<std::uint8_t>(1u << bit);

  if (value) {
    byte |= mask;
  } else {
    byte &= static_cast<std::uint8_t>(~mask);
  }
  return FramebufferError::kOk;
}

FramebufferError MutableFramebufferView::setRow(
    int y, std::span<const std::uint8_t> row) {
  if ((row.size_bytes() != STRIDE) || (y < 0) || (y >= height_)) {
    return FramebufferError::kOutOfBounds;
  }
  std::ranges::copy(row, &pixels_[y][0]);
  return FramebufferError::kOk;
}

std::optional<bool> MutableFramebufferView::getPixel(int x, int y) {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return std::nullopt;
  }

  auto& byte = pixels_[y][x / 8];
  const int bit = 7 - (x % 8);
  const auto mask = static_cast<std::uint8_t>(1u << bit);

  return byte & mask;
}
}  // namespace smartscale
