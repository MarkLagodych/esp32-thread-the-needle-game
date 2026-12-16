#ifndef TTN_DISPLAY_H
#define TTN_DISPLAY_H


#include <stdint.h>


/** Initializes and clears the display. */
void ttn_display_init(void);

void ttn_display_clear(void);

/**
    Draws an 8x8 bitmap at the specified position.

    No pixels can lie outside the display area!

    Octets contain pixel bits in big endian, i.e. the highest bit is the leftmost pixel.
    Pixels go left-to-right, top-to-bottom.
*/
void ttn_display_bitmap8x8(uint8_t const *bitmap, int x, int y);


/**
    Draws an 8x8 bitmap at the specified position.
    If `inverted` is true, the bitmap is drawn inverted (dark pixels become light and vice versa).

    No pixels can lie outside the display area!

    Octets contain pixel bits in big endian, i.e. the highest bit is the leftmost pixel.
    Pixels go left-to-right, top-to-bottom.
*/
void ttn_display_bitmap8x8_inverted(uint8_t const *bitmap, int x, int y, bool inverted);


/**
    Draws an 8x8 bitmap at the specified position.
    If `inverted` is true, the bitmap is drawn inverted (dark pixels become light and vice versa).

    No pixels can lie outside the display area!

    Octets contain pixel bits in big endian, i.e. the highest bit is the leftmost pixel.
    Each row takes two consecutive octets.
    Pixels go left-to-right, top-to-bottom.
*/
void ttn_display_bitmap16x16(uint8_t const *bitmap, int x, int y);

/**
    Draws text with a default font.
    The specified position (line, column) is measured in characters.

    No text can be drawn outside the display area!
*/
void ttn_display_text(char const *text, int line, int col);

/** Draws a fade-out animation that effectively clears the display. */
void ttn_display_fadeout(void);


#endif
