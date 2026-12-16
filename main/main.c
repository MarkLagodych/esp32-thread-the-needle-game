/*
Runs the game loop and draws the graphics on the display.

Implements a drawing optimization to minimize screen updates by only redrawing
the parts of the screen that have changed since the last frame.
The previous position of the moving hero is restored (the pillars and the target are redrawn)
and the hero is drawn at the new position.

If the old and the new positions intersect, in order to avoid blinking artifacts,
the region is expanded to 16x16 pixels to fit both positions and the hero is drawn inside
the restore region.
*/

#include "display.h"
#include "game.h"
#include "joystick.h"
#include "utils.h"

#include <freertos/FreeRTOS.h>

#include <esp_log.h>
#include <esp_random.h>
#include <freertos/task.h>
#include <stdlib.h>


static char const *const log_tag = "ttn-game";


static uint8_t const hero_sprite[] = {
    0b11111111, 0b11001001, 0b11011011, 0b11001001, 0b11111111, 0b10000001, 0b11000011, 0b11111111,
};

static uint8_t const target_sprite[] = {
    0b00000000, 0b00001000, 0b00001100, 0b11111110, 0b11111111, 0b11111110, 0b00001100, 0b00001000,
};

static uint8_t const pillar_sprite[] = {
    0b11111111, 0b10101011, 0b11010101, 0b10101011, 0b11010101, 0b10101011, 0b11010101, 0b11111111,
};


static void blink_sprite(uint8_t const *sprite, int x, int y)
{
    for (int i = 0; i < 10; i++)
    {
        bool invert = (i % 2 == 0);
        ttn_display_bitmap8x8_inverted(sprite, x, y, invert);
        vTaskDelay(150 / portTICK_PERIOD_MS);
    }
}


static void get_restore_region_info(struct ttn_game *game, int *x, int *y, int *size)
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

    for (int i = 0; i < ttn_pillar_count; i++)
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

    ttn_display_bitmap8x8(target_sprite, game->target_x, game->target_y);
}


/** Draws the pillars and the target in the restore region. */
static void restore_environment(
    struct ttn_game const *game,
    uint8_t *restore_region,
    int restore_x,
    int restore_y,
    int restore_size
)
{
    if (squares_collide(
            restore_x, restore_y, restore_size, game->target_x, game->target_y, ttn_sprite_size
        ))
    {
        int offset_x = game->target_x - restore_x;
        int offset_y = game->target_y - restore_y;

        blit(restore_region, restore_size, target_sprite, offset_x, offset_y);
    }

    for (int i = 0; i < ttn_pillar_count; i++)
    {
        int pillar_x = ttn_pillar_columns[i] * ttn_sprite_size;
        int hole_y = game->hole_positions[i] * ttn_sprite_size;

        if (pillar_x + ttn_sprite_size <= restore_x || pillar_x >= restore_x + restore_size)
        {
            continue;
        }

        for (int y = 0; y < ttn_height; y += ttn_sprite_size)
        {
            if (y >= hole_y && y < hole_y + ttn_hole_size * ttn_sprite_size)
            {
                continue;
            }

            if (!rects_collide(
                    pillar_x,
                    y,
                    ttn_sprite_size,
                    ttn_sprite_size,
                    restore_x,
                    restore_y,
                    restore_size,
                    restore_size
                ))
            {
                continue;
            }

            int offset_x = pillar_x - restore_x;
            int offset_y = y - restore_y;

            blit(restore_region, restore_size, pillar_sprite, offset_x, offset_y);
        }
    }
}


/** Returns true if the game is won, false otherwise. */
static bool run_game(void)
{
    static struct ttn_game game;

    /** Represents either an 8x8 or 16x16 bitmap. */
    static uint8_t restore_region[16 * 16 / 8] = {};


    ttn_game_init(&game);

    draw_level(&game);

    vTaskDelay(300 / portTICK_PERIOD_MS);


    for (;;)
    {
        fixed val = ttn_joystick_read();

        auto verdict = ttn_game_update(&game, val);

        if (verdict == TTN_GAME_VERDICT_COMPLETED)
        {
            return true;
        }

        int restore_size, restore_x, restore_y;
        get_restore_region_info(&game, &restore_x, &restore_y, &restore_size);

        memset(restore_region, 0, sizeof(restore_region));
        restore_environment(&game, restore_region, restore_x, restore_y, restore_size);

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

        int frame_delay_ms = roundx(1000 * ttn_time_step);
        vTaskDelay(frame_delay_ms / portTICK_PERIOD_MS);

        if (verdict == TTN_GAME_VERDICT_COLLIDED)
        {
            blink_sprite(hero_sprite, game.hero_x, game.hero_y);
            return false;
        }
    }
}


static void show_start_screen(void)
{
    ttn_display_clear();
    ttn_display_text("THREAD", 2, 4);
    ttn_display_text("THE", 3, 5);
    ttn_display_text("NEEDLE", 4, 6);
    ttn_display_text("by Mark Lagodych", 6, 0);

    vTaskDelay(5000 / portTICK_PERIOD_MS);

    ttn_display_fadeout();
}


static void show_score(int score)
{
    char score_str[12];
    snprintf(score_str, sizeof(score_str), "Score: %d", score);

    ttn_display_clear();
    ttn_display_text("GOOD JOB!", 3, 3);
    ttn_display_text(score_str, 5, 3);

    vTaskDelay(3000 / portTICK_PERIOD_MS);
}


static void show_game_over(int score)
{
    char score_str[12];
    snprintf(score_str, sizeof(score_str), "Score: %d", score);

    ttn_display_clear();
    ttn_display_text("GAME OVER!", 3, 3);
    ttn_display_text(score_str, 5, 3);

    vTaskDelay(5000 / portTICK_PERIOD_MS);

    ttn_display_fadeout();
}


void app_main(void)
{
    ttn_joystick_init();
    ttn_display_init();
    srand(esp_random());

    show_start_screen();

    int score = 0;
    for (;;)
    {
        bool won = run_game();

        if (won)
        {
            score++;
            show_score(score);
        }
        else
        {
            show_game_over(score);
            break;
        }
    }

    ESP_LOGI(log_tag, "Game over. Score: %d", score);

    esp_restart();
}
