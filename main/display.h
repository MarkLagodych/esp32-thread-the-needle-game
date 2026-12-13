#ifndef TTN_DISPLAY_H
#define TTN_DISPLAY_H


#include <stdint.h>


/** Initializes and clears the display. */
void ttn_display_init(void);

void ttn_display_clear(void);

/** Pixels go left-to-right, top-to-bottom. */
void ttn_display_bitmap8x8(uint8_t const *bitmap, int x, int y);

void ttn_display_bitmap8x8_inverted(uint8_t const *bitmap, int x, int y, bool inverted);

/** Pixels go left-to-right, top-to-bottom. Each row takes two consecutive octets. */
void ttn_display_bitmap16x16(uint8_t const *bitmap, int x, int y);

void ttn_display_text(char const *text, int line, int col);

void ttn_display_fadeout(void);


#endif
