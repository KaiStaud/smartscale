#pragma once
/*
 * IDisplay.hpp
 * Created on: 2026-11-21
 * Integration interface between a displaydriver and FramebufferView.
 */

#include "framebuffer/FramebufferView.hpp"
namespace smartscale {
/*
Result of a display operation
*/
enum class DisplayError {
  kNotInitialized,
  kInvalidArgument,  // view is faulty
  kTransportError,   // Transmission error
  kOk
};

struct DisplaySize {
  std::uint16_t width;
  std::uint16_t height;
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
   * The caller owns the framebuffer and keeps it valid and unchanged until
   * this call returns. The driver must finish or abort all reads of the buffer
   * before returning, including on error. No view or reference to its pixel
   * data may outlive the call within the driver.
   *
   * Check initialization before validating the view or querying size().
   * Both view dimensions must match size() exactly. Validate the entire
   * view, including any padding bits, before starting the transfer.
   *
   * @param view Non-owning view of the full framebuffer.
   * @retval DisplayError::kNotInitialized Initialization has not succeeded.
   * @retval DisplayError::kInvalidArgument The view is invalid or its
   * dimensions do not match the expected frame size.
   * @retval DisplayError::kTransportError The backend reported a failed or
   * incomplete transfer.
   * @retval DisplayError::kOk The full frame transfer completed successfully.
   */
  virtual DisplayError present(FramebufferView view) = 0;
  /*
   * @brief: Returns the expected frame width and height in pixels after
   * successful initialization
   */
  virtual DisplaySize size() const = 0;
};
}  // namespace smartscale
