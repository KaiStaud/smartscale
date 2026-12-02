#ifndef SMARTSCALE_U8G2_SDL_400X240_H
#define SMARTSCALE_U8G2_SDL_400X240_H

#include "u8g2.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
  U8G2_SDL_WIDTH = 400,
  U8G2_SDL_HEIGHT = 240,
  U8G2_SDL_BUFFER_SIZE = U8G2_SDL_WIDTH * U8G2_SDL_HEIGHT / 8
};

/* Single SDL display, main thread only. The caller owns buffer and keeps its
 * 12000 bytes alive until the context is no longer used. Rows are MSB-first,
 * 0 = white, 1 = black. Supports full-buffer SendBuffer/FirstPage/NextPage;
 * partial tile updates and display flip mode are not supported.
 * InitDisplay creates a 1:1 window. SDL failures terminate with EXIT_FAILURE.
 */
void u8g2_SetupBuffer_SDL_400x240(u8g2_t* u8g2, const u8g2_cb_t* rotation,
                                  uint8_t* buffer);
void u8g2_SDL_400x240_Close(void);

#ifdef __cplusplus
}
#endif

#endif
