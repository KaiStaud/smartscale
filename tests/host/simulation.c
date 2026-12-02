#include <SDL2/SDL.h>
#include <stdio.h>

#include "u8g2.h"
#include "u8g2_sdl_400x240.h"

u8g2_t u8g2;
static uint8_t framebuffer[U8G2_SDL_BUFFER_SIZE];

int main(void) {
  u8g2_SetupBuffer_SDL_400x240(&u8g2, U8G2_R0, framebuffer);
  u8x8_InitDisplay(u8g2_GetU8x8(&u8g2));
  u8x8_SetPowerSave(u8g2_GetU8x8(&u8g2), 0);
  u8g2_ClearBuffer(&u8g2);

  for (;;) {
    u8g2_FirstPage(&u8g2);
    do {
      u8g2_SetFont(&u8g2, u8g2_font_6x12_tf);
      u8g2_DrawStr(&u8g2, 5, 17, "hello world 123");
      u8g2_DrawStr(&u8g2, 5, 27, "abcabcabc");
      u8g2_SetFont(&u8g2, u8g2_font_open_iconic_embedded_1x_t);
      u8g2_DrawGlyph(&u8g2, 2, 56, 0x0041);

    } while (u8g2_NextPage(&u8g2));
    SDL_Delay(3000);
    u8g2_SDL_400x240_Close();
    return 0;
  }
}
