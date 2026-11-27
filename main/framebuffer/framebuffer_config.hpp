#pragma once
namespace smartscale {
static constexpr int FRAMEBUFFER_WIDTH = 400;
static constexpr int FRAMEBUFFER_HEIGHT = 240;
static_assert(FRAMEBUFFER_WIDTH > 0 && FRAMEBUFFER_WIDTH % 8 == 0);
static_assert(FRAMEBUFFER_HEIGHT > 0);
static constexpr int STRIDE = FRAMEBUFFER_WIDTH / 8;
static constexpr int FRAMEBUFFER_SIZE = STRIDE * FRAMEBUFFER_HEIGHT;
}  // namespace smartscale
