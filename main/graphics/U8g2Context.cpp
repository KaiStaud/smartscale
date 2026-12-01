#include "U8g2Context.hpp"

#include <assert.h>

#include "framebuffer/framebuffer_config.hpp"
namespace smartscale::graphics {
/**
 * @brief Initializes the U8g2 context and binds the framebuffer.
 *
 * @param view Mutable view of the external framebuffer.
 *
 * @pre The framebuffer pointer is not null.
 * @pre The framebuffer satisfies the Smartscale memory contract.
 * @pre The framebuffer outlives this context.
 *
 * @post The U8g2 context is fully initialized.
 * @post The external framebuffer is bound.
 * @post The framebuffer contents remain unchanged.
 *
 * @note Detectable contract violations are checked using
 * assertions when enabled.
 */
U8g2Context::U8g2Context(MutableFramebufferView view) {
  // u8g2 divides framebuffer in 8x8 tiles. We need to ensure that the display
  // dimensions fit into even tiles
  static_assert(FRAMEBUFFER_HEIGHT % 8 == 0);
  static_assert(sizeof(u8g2_uint_t) >= 2);

  auto framebuffer_address = view.getFrameBufferStart();
  assert(framebuffer_address != nullptr);

  // Use dummy callbacks because Sharp driver transfer data to chip.
  u8g2_SetupDisplay(&u8g2_display, u8x8_d_ls027b7dh01_400x240, u8x8_cad_001,
                    u8x8_dummy_cb, u8x8_dummy_cb);

  // Dimensions should match after initialization
  // If they don't u8g2 will not render correctly
  //  assert(u8g2_GetDisplayWidth(u8g2_GetU8x8(&u8g2_display)) ==
  //         FRAMEBUFFER_WIDTH);

  //  assert(u8g2_GetDisplayHeight(u8g2_GetU8x8(&u8g2_display)) ==
  //         FRAMEBUFFER_HEIGHT);

  u8g2_SetupBuffer(&u8g2_display, framebuffer_address, view.height() / 8,
                   u8g2_ll_hvline_horizontal_right_lsb, U8G2_R0);

  assert(u8g2_GetBufferPtr(&u8g2_display) == framebuffer_address);

  assert(u8g2_GetBufferSize(&u8g2_display) == FRAMEBUFFER_SIZE);
}

u8g2_t* U8g2Context::context() noexcept { return &u8g2_display; }

}  // namespace smartscale::graphics
