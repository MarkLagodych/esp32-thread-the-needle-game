#include "display.h"
#include "joystick.h"
#include "utils.h"

#include <freertos/FreeRTOS.h>

#include <esp_log.h>
#include <freertos/task.h>


// static char const *const tag = "pong";

int constexpr hero_size = 8;

static uint8_t const hero[hero_size] = {
    0b1111'1111, 0b1100'1001, 0b1101'1011, 0b1100'1001,
    0b1111'1111, 0b1000'0001, 0b1100'0011, 0b1111'1111,
};


/** Represents either an 8x8 or 16x16 bitmap. */
static uint8_t restore_region[16 * 16 / 8] = {};

static void clear_restore_region(void)
{
    memset(restore_region, 0, sizeof(restore_region));
}


void app_main(void)
{
    pong_joystick_init();
    pong_display_init();

    int constexpr hero_max_x = pong_display_width - hero_size;
    int constexpr hero_max_y = pong_display_height - hero_size;

    int x = pong_display_width / 2;
    int y = 0;
    int d = 1;

    int old_x = x;
    int old_y = y;


    for (;;)
    {
        int val = pong_joystick_read();
        x = (hero_max_x * val) / PONG_JOYSTICK_MAX;

        int new_y = y + d;
        if (!(0 <= y && y < hero_max_y))
        {
            d = -d;
            new_y = y + d;
        }
        y = new_y;

        int restore_size = 8;
        int restore_x = old_x;
        int restore_y = old_y;

        if (pong_squares_collide(old_x, old_y, hero_size, x, y, hero_size))
        {
            restore_size = 16;

            restore_x = pong_min(old_x, x);
            restore_y = pong_min(old_y, y);

            restore_x = pong_clamp(restore_x, 0, pong_display_width - restore_size);
            restore_y = pong_clamp(restore_y, 0, pong_display_height - restore_size);
        }

        clear_restore_region();
        // TODO restore obstacles in the region

        if (restore_size == 8)
        {
            pong_display_bitmap8x8(restore_region, restore_x, restore_y);

            pong_display_bitmap8x8(hero, x, y);
        }
        else
        {
            int hero_offset_x = x - restore_x;
            int hero_offset_y = y - restore_y;
            pong_blit(restore_region, restore_size, hero, hero_offset_x, hero_offset_y);

            pong_display_bitmap16x16(restore_region, restore_x, restore_y);
        }

        old_x = x;
        old_y = y;

        vTaskDelay(32 / portTICK_PERIOD_MS);
    }


    esp_restart();
}
