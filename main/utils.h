#ifndef TTN_UTILS_H
#define TTN_UTILS_H

#include <stdint.h>

int ttn_min(int a, int b);
int ttn_max(int a, int b);
int ttn_clamp(int value, int min, int max);

/**
    Performs bit-block tranfser (blit) from `src` to `dst`.
    `src` is a 8x8 tile, and `dst` is a square of size `dst_size` (8 or 16).

    This function clips `src` to the bounds of `dst`.
*/
void ttn_blit(uint8_t *dst, int dst_size, uint8_t const *src, int x_offset, int y_offset);

bool ttn_rects_collide(int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1);

bool ttn_squares_collide(int x0, int y0, int size0, int x1, int y1, int size1);

#endif
