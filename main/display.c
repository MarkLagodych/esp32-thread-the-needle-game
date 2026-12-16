#include "display.h"

#include <font8x8_basic.h>
#include <ssd1306.h>
#include <string.h>


int constexpr width = 128;
int constexpr height = 64;

// GPIO pins
int16_t constexpr sda_pin = 21;
int16_t constexpr scl_pin = 22;
int16_t constexpr rst_pin = -1; // Not connected


static SSD1306_t display;


void ttn_display_init(void)
{
    i2c_master_init(&display, sda_pin, scl_pin, rst_pin);
    ssd1306_init(&display, width, height);

    ssd1306_clear_screen(&display, false);
    ssd1306_contrast(&display, 0xff);
}

void ttn_display_clear(void)
{
    ssd1306_clear_screen(&display, false);
}

void ttn_display_bitmap8x8(uint8_t const *bitmap, int x, int y)
{
    ssd1306_bitmaps(&display, x, y, bitmap, 8, 8, false);
}

void ttn_display_bitmap8x8_inverted(uint8_t const *bitmap, int x, int y, bool inverted)
{
    ssd1306_bitmaps(&display, x, y, bitmap, 8, 8, inverted);
}

void ttn_display_bitmap16x16(uint8_t const *bitmap, int x, int y)
{
    ssd1306_bitmaps(&display, x, y, bitmap, 16, 16, false);
}

void ttn_display_text(char const *text, int line, int col)
{
    size_t len = strlen(text);

    int x = col * 8;
    for (size_t i = 0; i < len; i++)
    {
        int c = text[i];
        if (c < 32 || c > 127)
            c = '?';

        ssd1306_display_image(&display, line, x, font8x8_basic_tr[c], 8);

        x += 8;
        if (x >= width)
            break;
    }
}

void ttn_display_fadeout(void)
{
    ssd1306_fadeout(&display);
}
