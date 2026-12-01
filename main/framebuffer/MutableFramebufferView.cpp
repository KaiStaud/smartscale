#include "MutableFramebufferView.hpp"

#include <algorithm>
namespace smartscale {

MutableFramebufferView::MutableFramebufferView(uint8_t* data, int width,
                                               int height)
    : pixels_(data), width_(width), height_(height) {
  stride_ = width_ / 8;
}

FramebufferError MutableFramebufferView::setPixel(int x, int y, bool value) {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return FramebufferError::kOutOfBounds;
  }

  auto& byte = pixels_[x / 8 + y * stride_];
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
  if ((row.size_bytes() != stride_) || (y < 0) || (y >= height_)) {
    return FramebufferError::kOutOfBounds;
  }
  std::ranges::copy(row, pixels_ + y * stride_);
  return FramebufferError::kOk;
}

std::optional<bool> MutableFramebufferView::getPixel(int x, int y) {
  if ((x >= width_) || (x < 0) || (y >= height_) || (y < 0)) {
    return std::nullopt;
  }

  auto& byte = pixels_[x / 8 + y * stride_];
  const int bit = 7 - (x % 8);
  const auto mask = static_cast<std::uint8_t>(1u << bit);

  return byte & mask;
}

int MutableFramebufferView::width() const { return width_; }

int MutableFramebufferView::height() const { return height_; }

std::size_t MutableFramebufferView::stride_bytes() const { return width_ / 8; }

uint8_t* MutableFramebufferView::getFrameBufferStart() { return pixels_; };

}  // namespace smartscale
