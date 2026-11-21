#include "FakeDisplay.hpp"

#include <algorithm>

#include "FramebufferView.hpp"
#include "display_drivers/IDisplay.hpp"

namespace smartscale::display_drivers {

FakeDisplay::FakeDisplay() {}

DisplayError FakeDisplay::initialize() { is_initialized_ = true; }

DisplayError FakeDisplay::present(FramebufferView view) {
  if (!is_initialized_) {
    return DisplayError::kNotInitialized;
  }

  if (view.width() < 0 || view.height() < 0) {
    return DisplayError::kInvalidArgument;
  }

  // Loop over height
  for (std::size_t row = 0; row < view.height(); ++row) {
    // Copy into framebuffer
    std::ranges::copy(view.row(row));
  }
}

DisplaySize FakeDisplay::size() const {}

DisplayError FakeDisplay::print(std::ostream& out) const {}

}  // namespace smartscale::display_drivers
