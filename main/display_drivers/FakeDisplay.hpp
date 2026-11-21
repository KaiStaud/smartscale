#pragma once
#include <ostream>

#include "FramebufferView.hpp"
#include "IDisplay.hpp"
#include "framebuffer/framebuffer.hpp"

namespace smartscale::display_drivers {
class FakeDisplay : public smartscale::IDisplay {
 public:
  /**
   * @brief Creates an uninitialized display without a frame.
   */
  FakeDisplay();
  DisplayError initialize() override;
  /**
   * @brief Stores its own copy of the frame on success.
   *
   * If present() fails, the previously stored frame remains unchanged.
   */
  DisplayError present(FramebufferView view) override;
  DisplaySize size() const override;
  /**
   * @brief Writes the last successfully presented frame as ASCII art.
   *
   * Each pixel is written as '#' for black or '.' for white.
   * Each image row ends with a newline.
   *
   * @param out Output stream to write the image to.
   * @retval DisplayError::kNotInitialized The display is uninitialized.
   * The stream remains unchanged.
   * @retval DisplayError::kInvalidArgument The display is initialized but
   * has no stored frame. The stream remains unchanged.
   * @retval DisplayError::kTransportError The stream reported a write failure.
   * The stream may already contain part of the image.
   * @retval DisplayError::kOk The full image was written to the stream.
   */
  DisplayError print(std::ostream& out) const;

 private:
  Framebuffer framebuffer_;
  bool is_initialized_ = false;
  bool frame_saved_ = false;
};
}  // namespace smartscale::display_drivers
