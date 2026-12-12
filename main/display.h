#ifndef PONG_DISPLAY_H
#define PONG_DISPLAY_H


#include <stdint.h>


int constexpr pong_display_width = 128;
int constexpr pong_display_height = 64;

/** Initializes and clears the display. */
void pong_display_init(void);

void pong_display_clear(void);

/** Pixels go left-to-right, top-to-bottom. */
void pong_display_bitmap8x8(uint8_t const *bitmap, int x, int y);

/** Pixels go left-to-right, top-to-bottom. Each row takes two consecutive octets. */
void pong_display_bitmap16x16(uint8_t const *bitmap, int x, int y);


#endif
