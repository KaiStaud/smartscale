#pragma once
namespace smartscale {
static constexpr int FRAMEBUFFER_WIDTH = 320;  // in pixels
static constexpr int STRIDE =
    FRAMEBUFFER_WIDTH / 8 + (FRAMEBUFFER_WIDTH % 8 != 0);  // in bytes
static constexpr int FRAMEBUFFER_HEIGHT = 240;             // in pixels
}  // namespace smartscale
