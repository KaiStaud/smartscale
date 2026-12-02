#pragma once

#include <u8g2.h>

#include "../framebuffer/GenericFramebufferView.hpp"

namespace smartscale::graphics {
/**
 * @brief Initialization adapter for the U8g2 graphics library.
 *
 * @details Owns and initializes a U8g2 context.
 * Does not implement rendering methods.Use u8g2 draw methods directly.
 *
 * @invariant The framebuffer binding remains unchanged.
 * @invariant The context address remains stable.
 *
 * @note Does not own or allocate framebuffer memory.
 * @note Use display encoders and drivers to transmit framebuffer to hardware.
 * @note Neither copyable nor movable.
 *
 * @warning The bound framebuffer must outlive this object.
 * @warning Concurrent access requires external synchronization.
 *
 * @see MutableFramebufferView
 * @see Framebuffer
 */
class U8g2Context {
 public:
  /**
  @brief Initializes u8g2 display
  @pre View needs to be not a null-ptr.
  @post provides an initialized u8g2 display with 0° rotation.
   **/
  explicit U8g2Context(MutableFramebufferView view);

  // Delete move and copy constructor.
  // Address should stay constant over lifetime.
  U8g2Context(const U8g2Context&) = delete;
  U8g2Context& operator=(const U8g2Context&) = delete;

  U8g2Context(U8g2Context&&) = delete;
  U8g2Context& operator=(U8g2Context&&) = delete;

  /**
   * @brief Provides access to the initialized U8g2 context.
   *
   * @return Non-owning, non-null pointer to the internal context.
   *
   * @note The pointer remains valid during the lifetime
   * of this object.
   *
   * @warning Do not change the framebuffer binding,
   * display geometry, rotation or hardware callbacks.
   *
   * @warning Do not use U8g2 display communication
   * or page-buffer functions.
   *
   * @warning The returned pointer must not be freed.
   */
  u8g2_t* context() noexcept;

 private:
  u8g2_t u8g2_display{};  ///< owned u8g2 context for drawing operation
};
}  // namespace smartscale::graphics
