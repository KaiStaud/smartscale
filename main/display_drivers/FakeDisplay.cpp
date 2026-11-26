#include "FakeDisplay.hpp"

#include <array>
#include <cstdint>

#include "IDisplay.hpp"
namespace smartscale::display_drivers {

FakeDisplay::FakeDisplay() {}

DisplayError FakeDisplay::initialize() {
  is_initialized_ = true;
  return DisplayError::kOk;
}

/**
@brief check that views's stride does match the displays
**/

DisplayError FakeDisplay::present(FramebufferView view) {
  if (!is_initialized_) {
    return DisplayError::kNotInitialized;
  }

  static_assert((FRAMEBUFFER_WIDTH > 0),
                "Display width needs to be a positive integer");
  static_assert((FRAMEBUFFER_HEIGHT > 0),
                "Display height needst to be a positive integer");
  static_assert((FRAMEBUFFER_WIDTH % 8 == 0),
                "Width needs to be multiple of eight");

  // destination is allowed to be out-of-scope after returning present().
  // The framebuffer is a member and will remain after returning.
  MutableFramebufferView destination = framebuffer_.view();

  for (int y = 0; y < view.height(); ++y) {
    const auto source_row = view.row(y);
    if (destination.setRow(y, source_row) != FramebufferError::kOk) {
      return DisplayError::kTransportError;
    }
  }
  frame_saved_ = true;
  return DisplayError::kOk;
}

PresentationError FakeDisplay::print(std::ostream& out) const {
  if (!is_initialized_) {
    return PresentationError::kNoFrameAvailable;
  }

  if (!frame_saved_) {
    return PresentationError::kNoFrameAvailable;
  }

  try {
    if (writeFrame(out) == DisplayError::kTransportError) {
      return PresentationError::kStreamError;
    }
  } catch (const std::ios_base::failure&) {
    return PresentationError::kStreamError;
  }
  return PresentationError::kNoError;
}

DisplayError FakeDisplay::writeFrame(std::ostream& out) const {
  const auto const_view = framebuffer_.view();
  for (auto y = 0; y < const_view.height(); y++) {
    for (auto x = 0; x < const_view.width(); x++) {
      auto is_set = const_view.get_pixel(x, y).value();
      const char pixel_char = is_set ? '#' : '.';
      if (!out.put(pixel_char)) {
        return DisplayError::kTransportError;
      }
    }
    if (!out.put('\n')) {
      return DisplayError::kTransportError;
    }
  }
  return DisplayError::kOk;
}

}  // namespace smartscale::display_drivers
