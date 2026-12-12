#include "utils.h"

int pong_min(int a, int b)
{
    return a < b ? a : b;
}

int pong_max(int a, int b)
{
    return a > b ? a : b;
}

int pong_clamp(int value, int min, int max)
{
    if (value < min)
        return min;

    if (value > max)
        return max;

    return value;
}

bool pong_rects_collide(int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1)
{
    return !(x0 + w0 <= x1 || x1 + w1 <= x0 || y0 + h0 <= y1 || y1 + h1 <= y0);
}

bool pong_squares_collide(int x0, int y0, int size0, int x1, int y1, int size1)
{
    return !(x0 + size0 <= x1 || x1 + size1 <= x0 || y0 + size0 <= y1 || y1 + size1 <= y0);
}

static int rshift(int x, int offset)
{
    return (offset >= 0) ? (x >> offset) : (x << -offset);
}

int constexpr src_size = 8;

static void blit_8x8(uint8_t *dst, uint8_t const *src, int x_offset, int y_offset)
{
    int constexpr dst_size = 8;

    int y_end = pong_min(y_offset + src_size, dst_size);
    for (int y = y_offset; y < y_end; y++)
    {
        int transfered_bits = rshift(src[y - y_offset], x_offset);
        int transfered_mask = rshift(0xff, x_offset);

        int old_value = dst[y];

        int new_value = (old_value & ~transfered_mask) | transfered_bits;

        dst[y] = new_value;
    }
}

static void blit_16x16(uint8_t *dst, uint8_t const *src, int x_offset, int y_offset)
{
    int constexpr dst_size = 16;
    int constexpr dst_row_size = 2; // 16 bits / 8 bits per byte

    int y_end = pong_min(y_offset + src_size, dst_size);
    for (int y = y_offset; y < y_end; y++)
    {
        int transfered_bits = rshift(src[y - y_offset] << 8, x_offset);
        int transfered_mask = rshift(0xff00, x_offset);

        uint8_t *data = dst + y * dst_row_size;
        int old_value = data[0] << 8 | data[1];

        int new_value = (old_value & ~transfered_mask) | transfered_bits;

        data[0] = new_value >> 8;
        data[1] = new_value;
    }
}

void pong_blit(uint8_t *dst, int dst_size, uint8_t const *src, int x_offset, int y_offset)
{
    if (!pong_squares_collide(0, 0, dst_size, x_offset, y_offset, src_size))
    {
        return;
    }

    if (dst_size == 8)
    {
        blit_8x8(dst, src, x_offset, y_offset);
    }
    else
    {
        blit_16x16(dst, src, x_offset, y_offset);
    }
}
