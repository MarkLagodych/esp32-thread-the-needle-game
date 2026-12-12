#ifndef PONG_UTILS_H
#define PONG_UTILS_H

#include <stdint.h>

int pong_min(int a, int b);
int pong_max(int a, int b);
int pong_clamp(int value, int min, int max);

/**
    Performs bit-block tranfser (blit) from `src` to `dst`.
    `src` is a 8x8 tile, and `dst` is a square of size `dst_size` (8 or 16).

    This function clips `src` to the bounds of `dst`.
*/
void pong_blit(uint8_t *dst, int dst_size, uint8_t const *src, int x_offset, int y_offset);

bool pong_rects_collide(int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1);

bool pong_squares_collide(int x0, int y0, int size0, int x1, int y1, int size1);

#endif
