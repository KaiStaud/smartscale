#include <SDL.h>

#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cstring>

#include "u8g2_sdl_400x240.h"

TEST_CASE("SDL renders the entire 400x240 MSB-first framebuffer", "[SDL]") {
  struct Cleanup {
    ~Cleanup() { u8g2_SDL_400x240_Close(); }
  } cleanup;
  std::array<uint8_t, U8G2_SDL_BUFFER_SIZE> buffer{};
  u8g2_t context;
  u8g2_SetupBuffer_SDL_400x240(&context, U8G2_R0, buffer.data());
  REQUIRE(u8g2_GetDisplayWidth(&context) == 400);
  REQUIRE(u8g2_GetDisplayHeight(&context) == 240);
  REQUIRE(u8g2_GetBufferSize(&context) == 12000);
  REQUIRE(u8g2_GetBufferPtr(&context) == buffer.data());
  u8g2_InitDisplay(&context);
  u8g2_SetPowerSave(&context, 0);

  SDL_Window* window = SDL_GetKeyboardFocus();
  // The dummy video driver does not assign keyboard focus.
  if (window == nullptr) window = SDL_GetWindowFromID(1);
  REQUIRE(window != nullptr);
  SDL_Surface* surface = SDL_GetWindowSurface(window);
  REQUIRE(surface != nullptr);
  REQUIRE(surface->w == 400);
  REQUIRE(surface->h == 240);

  const std::array<SDL_Point, 8> points{{{0, 0},
                                         {7, 0},
                                         {8, 0},
                                         {255, 7},
                                         {256, 8},
                                         {399, 0},
                                         {0, 239},
                                         {399, 239}}};
  auto verify = [&](bool drawn) {
    REQUIRE(SDL_LockSurface(surface) == 0);
    bool matches = true;
    for (int y = 0; y < 240; ++y) {
      for (int x = 0; x < 400; ++x) {
        bool black = false;
        for (const auto& point : points)
          if (drawn && point.x == x && point.y == y) black = true;
        Uint32 pixel = 0;
        const auto* address = static_cast<const uint8_t*>(surface->pixels) +
                              y * surface->pitch +
                              x * surface->format->BytesPerPixel;
        std::memcpy(&pixel, address, surface->format->BytesPerPixel);
        const Uint8 color = black ? 0 : 255;
        matches &= pixel == SDL_MapRGB(surface->format, color, color, color);
      }
    }
    SDL_UnlockSurface(surface);
    REQUIRE(matches);
  };

  u8g2_FirstPage(&context);
  do {
    for (const auto& point : points) u8g2_DrawPixel(&context, point.x, point.y);
  } while (u8g2_NextPage(&context));
  for (const auto& point : points)
    REQUIRE((buffer[point.y * 50 + point.x / 8] & (0x80u >> (point.x % 8))) !=
            0);
  verify(true);

  u8g2_ClearBuffer(&context);
  u8g2_SendBuffer(&context);
  verify(false);
}
