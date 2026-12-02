#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <type_traits>

namespace smartscale {

enum class FramebufferError {
  kOk = 0,
  kOutOfBounds = 1,
};

template <typename T>
  requires(std::is_same_v<T, std::uint8_t> ||
           std::is_same_v<T, const std::uint8_t>)
class GenericFramebufferView {
 public:
  // The caller supplies storage for height * stride_bytes() bytes and keeps
  // it alive for as long as the view is used.
  explicit GenericFramebufferView(T* data, int width, int height) noexcept
      : pixels_(data),
        width_(width),
        height_(height),
        stride_(width > 0 ? (static_cast<std::size_t>(width) - 1) / 8 + 1 : 0) {
  }

  // Sets a pixel. true is black, false is white.
  FramebufferError setPixel(int x, int y, bool value) noexcept
    requires(!std::is_const_v<T>)
  {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
      return FramebufferError::kOutOfBounds;
    }

    auto& byte = pixels_[static_cast<std::size_t>(y) * stride_ +
                         static_cast<std::size_t>(x) / 8];
    const auto mask = static_cast<std::uint8_t>(1u << (7 - x % 8));

    if (value) {
      byte |= mask;
    } else {
      byte &= static_cast<std::uint8_t>(~mask);
    }
    return FramebufferError::kOk;
  }

  // Copies exactly stride_bytes() bytes, including any padding bits.
  FramebufferError setRow(int y, std::span<const std::uint8_t> row) noexcept
    requires(!std::is_const_v<T>)
  {
    if (y < 0 || y >= height_ || row.size_bytes() != stride_) {
      return FramebufferError::kOutOfBounds;
    }

    if (!row.empty()) {
      std::memmove(pixels_ + static_cast<std::size_t>(y) * stride_, row.data(),
                   stride_);
    }
    return FramebufferError::kOk;
  }

  // Returns true for black, false for white, or nullopt out of bounds.
  std::optional<bool> getPixel(int x, int y) const noexcept {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
      return std::nullopt;
    }

    const auto byte = pixels_[static_cast<std::size_t>(y) * stride_ +
                              static_cast<std::size_t>(x) / 8];
    const auto mask = static_cast<std::uint8_t>(1u << (7 - x % 8));
    return (byte & mask) != 0;
  }

  std::span<const uint8_t> row(int y) const noexcept {
    if ((y < 0) || (y >= height_)) {
      return {};
    }
    return {pixels_ + rowOffset(y), stride_bytes()};
  }
  int width() const noexcept { return width_; }
  int height() const noexcept { return height_; }
  std::size_t stride_bytes() const noexcept { return stride_; }
  T* getFrameBufferStart() const noexcept { return pixels_; }

 private:
  std::size_t rowOffset(int y) const noexcept {
    return static_cast<uint8_t>(y) * stride_bytes();
  }
  std::size_t byteIndex(int x, int y) const noexcept {
    return rowOffset(y) * static_cast<std::size_t>(x) / 8;
  }
  static uint8_t bitMask(int x) noexcept {
    return static_cast<std::uint8_t>(0x80u >> (x % 8));
  }

  T* pixels_;
  int width_;
  int height_;
  std::size_t stride_;
};

using FramebufferView = GenericFramebufferView<const std::uint8_t>;
using MutableFramebufferView = GenericFramebufferView<std::uint8_t>;

}  // namespace smartscale
