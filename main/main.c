#include "display.h"
#include "game.h"
#include "joystick.h"
#include "utils.h"

#include <freertos/FreeRTOS.h>

#include <esp_log.h>
#include <esp_random.h>
#include <freertos/task.h>
#include <stdlib.h>


// static char const *const tag = "ttn-game";

static struct ttn_game game;

static uint8_t const hero_sprite[] = {
    0b1111'1111, 0b1100'1001, 0b1101'1011, 0b1100'1001,
    0b1111'1111, 0b1000'0001, 0b1100'0011, 0b1111'1111,
};

static uint8_t const pillar_sprite[] = {
    0b1111'1111, 0b1100'1001, 0b1101'1011, 0b1100'1001,
    0b1111'1111, 0b1000'0001, 0b1100'0011, 0b1111'1111,
};


/** Represents either an 8x8 or 16x16 bitmap. */
static uint8_t restore_region[16 * 16 / 8] = {};

static void clear_restore_region(void)
{
    memset(restore_region, 0, sizeof(restore_region));
}


static void get_restore_region_info(struct ttn_game const *game, int *x, int *y, int *size)
{
    *size = 8;
    *x = game->old_hero_x;
    *y = game->old_hero_y;

    if (squares_collide(
            game->old_hero_x,
            game->old_hero_y,
            ttn_sprite_size,
            game->hero_x,
            game->hero_y,
            ttn_sprite_size
        ))
    {
        *size = 16;

        *x = min(game->old_hero_x, game->hero_x);
        *y = min(game->old_hero_y, game->hero_y);

        *x = clamp(*x, 0, ttn_width - *size);
        *y = clamp(*y, 0, ttn_height - *size);
    }
}


static void draw_level(struct ttn_game const *game)
{
    ttn_display_clear();

    for (int i = 0; i < 4; i++)
    {
        int pillar_x = ttn_pillar_columns[i] * ttn_sprite_size;
        int hole_y = game->hole_positions[i] * ttn_sprite_size;

        for (int y = 0; y < ttn_height; y += ttn_sprite_size)
        {
            if (y >= hole_y && y < hole_y + ttn_hole_size * ttn_sprite_size)
            {
                continue;
            }

            ttn_display_bitmap8x8(pillar_sprite, pillar_x, y);
        }
    }
}


void app_main(void)
{
    ttn_joystick_init();
    ttn_display_init();
    srand(esp_random());

    ttn_game_init(&game);

    draw_level(&game);

    for (;;)
    {
        fixed val = ttn_joystick_read();

        auto verdict = ttn_game_update(&game, val);

        if (verdict == TTN_GAME_VERDICT_COMPLETED)
        {
            break;
        }

        int restore_size, restore_x, restore_y;
        get_restore_region_info(&game, &restore_x, &restore_y, &restore_size);

        clear_restore_region();
        // TODO restore obstacles in the region

        if (restore_size == 8)
        {
            ttn_display_bitmap8x8(restore_region, restore_x, restore_y);

            ttn_display_bitmap8x8(hero_sprite, game.hero_x, game.hero_y);
        }
        else
        {
            int hero_offset_x = game.hero_x - restore_x;
            int hero_offset_y = game.hero_y - restore_y;
            blit(restore_region, restore_size, hero_sprite, hero_offset_x, hero_offset_y);

            ttn_display_bitmap16x16(restore_region, restore_x, restore_y);
        }

        fixed frame_delay_ms = mulx(ttn_time_step, FIXED(1000, 0));
        vTaskDelay(roundx(frame_delay_ms) / portTICK_PERIOD_MS);

        if (verdict == TTN_GAME_VERDICT_COLLIDED)
        {
            for (int i = 0; i < 10; i++)
            {
                bool invert = (i % 2 == 0);
                ttn_display_bitmap8x8_inverted(hero_sprite, game.hero_x, game.hero_y, invert);
                vTaskDelay(150 / portTICK_PERIOD_MS);
            }

            break;
        }
    }


    esp_restart();
}
