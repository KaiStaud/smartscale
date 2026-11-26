#pragma once
#include <ostream>

#include "IDisplay.hpp"
#include "framebuffer/FramebufferView.hpp"
#include "framebuffer/framebuffer.hpp"

namespace smartscale::display_drivers {

enum class PresentationError {
  kNoError = 0,
  kNoFrameAvailable = 1,
  kStreamError = 2,
};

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
   * @copydetails smartscale::IDisplay::present
   * @note A row-copy failure may leave the stored frame partially updated.
   */
  DisplayError present(FramebufferView view) override;
  /**
   * @brief Writes the stored frame as ASCII art.
   *
   * Each pixel is written as '#' for black or '.' for white.
   * Each image row ends with a newline.
   *
   * @param out Output stream to write the image to.
   * @retval PresentationError::kNoFrameAvailable No frame has been saved.
   * The stream remains unchanged.
   * @retval PresentationError::kStreamError A stream write failed.
   * The stream may already contain part of the image.
   * @retval PresentationError::kNoError The full image was written to the
   * stream.
   */
  PresentationError print(std::ostream& out) const;

 private:
  DisplayError writeFrame(std::ostream& out) const;

  Framebuffer framebuffer_;
  override bool is_initialized_ = false;
  bool frame_saved_ = false;
};
}  // namespace smartscale::display_drivers
