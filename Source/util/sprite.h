#ifndef SPRITE_H
#define SPRITE_H

#include <stdint.h>

#define SPRITE_SHEET_WIDTH 264
#define SPRITE_SHEET_HEIGHT 64
#define SPRITE_PIXELS_PER_BYTE 4
#define SPRITE_BITS_PER_PIXEL 2
#define SPRITE_DATA_SIZE 4224
#define SPRITE_PALETTE_SIZE 4U

#define FG_COLOR_1 0xCB24U
#define BG_COLOR 0xD5D4U
#define DARK_COLOR 0x2106U
#define GREEN_COLOR 0x6DE6U

extern const uint16_t sprite_palette[SPRITE_PALETTE_SIZE];
extern const uint8_t sprite_data[SPRITE_DATA_SIZE];

#endif /* SPRITE_H */
