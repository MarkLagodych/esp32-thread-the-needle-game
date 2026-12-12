#ifndef TTN_UTILS_H
#define TTN_UTILS_H

#include <stdint.h>


/**
    22.10 fixed-point number.

    Can be added/subtracted/negated with normal `+`/`-` operators.
    Requires functions like `mulx()`/`floorx()` for other operations.
*/
typedef int fixed;

int constexpr fixed_whole_bits = 22;
int constexpr fixed_fraction_bits = 10;

int constexpr fixed_one = 1 << fixed_fraction_bits;
int constexpr fixed_half = 1 << (fixed_fraction_bits - 1);
int constexpr fixed_quarter = 1 << (fixed_fraction_bits - 2);

/**
    WHOLE must be positive.
    DECIMAL_FRACTION must be in the range [0, 1000).
*/
#define FIXED_POSITIVE(WHOLE, DECIMAL_FRACTION) \
    (((WHOLE) << fixed_fraction_bits) | ((DECIMAL_FRACTION) * (1 << fixed_fraction_bits) / 1000))

/**
    WHOLE's sign is preserved.
    DECIMAL_FRACTION must be in the range [0, 1000).
*/
#define FIXED(WHOLE, DECIMAL_FRACTION) \
    ((WHOLE) < 0 ? -FIXED_POSITIVE(-(WHOLE), (DECIMAL_FRACTION)) \
                 : FIXED_POSITIVE((WHOLE), (DECIMAL_FRACTION)))

static inline fixed itox(int x)
{
    return x << fixed_fraction_bits;
}

static inline int floorx(fixed x)
{
    return x >> fixed_fraction_bits;
}

static inline int roundx(fixed x)
{
    return (x + fixed_half) >> fixed_fraction_bits;
}

static inline fixed mulx(fixed a, fixed b)
{
    return (a * b) >> fixed_fraction_bits;
}


static inline int min(int a, int b)
{
    return a < b ? a : b;
}
static inline int max(int a, int b)
{
    return a > b ? a : b;
}
static inline int clamp(int value, int min, int max)
{
    return value < min ? min : (value > max ? max : value);
}

/**
    Performs bit-block tranfser (blit) from `src` to `dst`.
    `src` is a 8x8 tile, and `dst` is a square of size `dst_size` (8 or 16).

    This function clips `src` to the bounds of `dst`.
*/
void blit(uint8_t *dst, int dst_size, uint8_t const *src, int x_offset, int y_offset);

bool rects_collide(int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1);

bool squares_collide(int x0, int y0, int size0, int x1, int y1, int size1);

#endif
