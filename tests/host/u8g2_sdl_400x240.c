#include "u8g2_sdl_400x240.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef U8G2_16BIT
#error "The 400-pixel SDL backend requires U8G2_16BIT"
#endif

static SDL_Window* window;
static SDL_Surface* surface;
static int video_initialized;

static const u8x8_display_info_t display_info = {
    .tile_width = U8G2_SDL_WIDTH / 8,
    .tile_height = U8G2_SDL_HEIGHT / 8,
    .pixel_width = U8G2_SDL_WIDTH,
    .pixel_height = U8G2_SDL_HEIGHT,
};

void u8g2_SDL_400x240_Close(void) {
  if (window != NULL) SDL_DestroyWindow(window);
  window = NULL;
  surface = NULL;
  if (video_initialized) SDL_QuitSubSystem(SDL_INIT_VIDEO);
  video_initialized = 0;
}

static void sdl_failure(void) {
  fprintf(stderr, "SDL 400x240: %s\n", SDL_GetError());
  u8g2_SDL_400x240_Close();
  exit(EXIT_FAILURE);
}

static uint8_t display_callback(u8x8_t* u8x8, uint8_t msg, uint8_t arg_int,
                                void* arg_ptr) {
  switch (msg) {
    case U8X8_MSG_DISPLAY_SETUP_MEMORY:
      u8x8_d_helper_display_setup_memory(u8x8, &display_info);
      return 1;
    case U8X8_MSG_DISPLAY_INIT:
      u8g2_SDL_400x240_Close();
      if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) sdl_failure();
      video_initialized = 1;
      window = SDL_CreateWindow("Smartscale 400x240", SDL_WINDOWPOS_UNDEFINED,
                                SDL_WINDOWPOS_UNDEFINED, U8G2_SDL_WIDTH,
                                U8G2_SDL_HEIGHT, 0);
      if (window == NULL) sdl_failure();
      surface = SDL_GetWindowSurface(window);
      if (surface == NULL) sdl_failure();
      return 1;
    case U8X8_MSG_DISPLAY_SET_POWER_SAVE:
    case U8X8_MSG_DISPLAY_SET_CONTRAST:
      return 1;
    case U8X8_MSG_DISPLAY_DRAW_TILE: {
      const u8x8_tile_t* tile = arg_ptr;
      if (surface == NULL || tile == NULL || tile->tile_ptr == NULL ||
          arg_int != 1 || tile->x_pos != 0 ||
          tile->cnt != display_info.tile_width ||
          tile->y_pos >= display_info.tile_height)
        return 0;

      /* u8g2 sends one complete eight-pixel-high band per callback. The
       * horizontal renderer stores eight MSB-first scanlines in that band. */
      for (int row = 0; row < 8; ++row) {
        for (int x = 0; x < U8G2_SDL_WIDTH; ++x) {
          const uint8_t byte =
              tile->tile_ptr[row * (U8G2_SDL_WIDTH / 8) + x / 8];
          const Uint8 color = (byte & (0x80u >> (x % 8))) ? 0 : 255;
          SDL_Rect pixel = {x, tile->y_pos * 8 + row, 1, 1};
          if (SDL_FillRect(surface, &pixel,
                           SDL_MapRGB(surface->format, color, color, color)) !=
              0)
            sdl_failure();
        }
      }
      return 1;
    }
    case U8X8_MSG_DISPLAY_REFRESH:
      if (window == NULL) return 0;
      if (SDL_UpdateWindowSurface(window) != 0) sdl_failure();
      return 1;
    default:
      return 0;
  }
}

void u8g2_SetupBuffer_SDL_400x240(u8g2_t* u8g2, const u8g2_cb_t* rotation,
                                  uint8_t* buffer) {
  u8g2_SetupDisplay(u8g2, display_callback, u8x8_cad_empty, u8x8_dummy_cb,
                    u8x8_dummy_cb);
  u8g2_SetupBuffer(u8g2, buffer, U8G2_SDL_HEIGHT / 8,
                   u8g2_ll_hvline_horizontal_right_lsb, rotation);
}
