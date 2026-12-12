#ifndef TTN_UTILS_H
#define TTN_UTILS_H

#include <stdint.h>


/** 22.10 fixed-point number. */
typedef int fixed;

int constexpr fixed_one = 1 << 10;
int constexpr fixed_whole_bits = 22;
int constexpr fixed_fraction_bits = 10;

static inline fixed itox(int x)
{
    return x << fixed_fraction_bits;
}

static inline fixed mkx(int whole, int fraction)
{
    return (whole << fixed_fraction_bits) | fraction;
}

static inline int floorx(fixed x)
{
    return x >> fixed_fraction_bits;
}

static inline int roundx(fixed x)
{
    return (x + (1 << (fixed_fraction_bits - 1))) >> fixed_fraction_bits;
}

static inline fixed mulx(fixed a, fixed b)
{
    return (a * b) >> fixed_fraction_bits;
}


static inline int ttn_min(int a, int b)
{
    return a < b ? a : b;
}
static inline int ttn_max(int a, int b)
{
    return a > b ? a : b;
}
static inline int ttn_clamp(int value, int min, int max)
{
    return value < min ? min : (value > max ? max : value);
}

/**
    Performs bit-block tranfser (blit) from `src` to `dst`.
    `src` is a 8x8 tile, and `dst` is a square of size `dst_size` (8 or 16).

    This function clips `src` to the bounds of `dst`.
*/
void ttn_blit(uint8_t *dst, int dst_size, uint8_t const *src, int x_offset, int y_offset);

bool ttn_rects_collide(int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1);

bool ttn_squares_collide(int x0, int y0, int size0, int x1, int y1, int size1);

#endif
