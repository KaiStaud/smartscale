#pragma once
/*
 * IDisplay.hpp
 * Created on: 2026-11-21
 * Integration interface between a displaydriver and FramebufferView.
 */

#include "framebuffer/GenericFramebufferView.hpp"
namespace smartscale {
/*
Result of a display operation
*/
enum class DisplayError {
  kNotInitialized,
  kTransportError,  // Transmission error
  kOk
};

class IDisplay {
 public:
  virtual ~IDisplay() {};
  /**
   * @brief Initialize the display and prepare it for frame transfers.
   *
   * @retval DisplayError::kOk The display is ready. If it is already
   * initialized, this call returns without reinitializing it.
   * @retval DisplayError::kTransportError A required communication step
   * failed. The display remains uninitialized, and the caller may retry.
   */
  virtual DisplayError initialize() = 0;
  /**
   * @brief Synchronously transfer the full framebuffer to the display.
   *
   * @param view Non-owning view of the full framebuffer.
   * @pre The caller keeps the framebuffer valid and unchanged until this call
   * returns.
   * @pre The view dimensions match the display configuration, and the stride
   * is exactly the width in pixels divided by eight.
   * @post All access to the caller's framebuffer has ended, including on error.
   * @retval DisplayError::kNotInitialized Initialization has not succeeded.
   * @retval DisplayError::kTransportError The frame transfer could not be
   * completed.
   * @retval DisplayError::kOk The full frame transfer completed successfully.
   */
  virtual DisplayError present(FramebufferView view) = 0;
};
}  // namespace smartscale
