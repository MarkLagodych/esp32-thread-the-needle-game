#ifndef TTN_DISPLAY_H
#define TTN_DISPLAY_H


#include <stdint.h>


int constexpr ttn_display_width = 128;
int constexpr ttn_display_height = 64;

/** Initializes and clears the display. */
void ttn_display_init(void);

void ttn_display_clear(void);

/** Pixels go left-to-right, top-to-bottom. */
void ttn_display_bitmap8x8(uint8_t const *bitmap, int x, int y);

/** Pixels go left-to-right, top-to-bottom. Each row takes two consecutive octets. */
void ttn_display_bitmap16x16(uint8_t const *bitmap, int x, int y);


#endif
