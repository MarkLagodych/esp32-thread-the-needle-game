#include "display.h"

#include <ssd1306.h>


// GPIO pins
int16_t constexpr sda_pin = 21;
int16_t constexpr scl_pin = 22;
int16_t constexpr rst_pin = 15;


static SSD1306_t display;


void pong_display_init(void)
{
    i2c_master_init(&display, sda_pin, scl_pin, rst_pin);
    ssd1306_init(&display, pong_display_width, pong_display_height);

    ssd1306_clear_screen(&display, false);
    ssd1306_contrast(&display, 0xff);
}

void pong_display_clear(void)
{
    ssd1306_clear_screen(&display, false);
}

void pong_display_bitmap8x8(uint8_t const *bitmap, int x, int y)
{
    ssd1306_bitmaps(&display, x, y, bitmap, 8, 8, false);
}

void pong_display_bitmap16x16(uint8_t const *bitmap, int x, int y)
{
    ssd1306_bitmaps(&display, x, y, bitmap, 16, 16, false);
}
