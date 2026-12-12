#include "game.h"

#include <stdlib.h>

fixed constexpr vx = FIXED(0, 500); // 0.5 px/step

fixed constexpr max_friction = fixed_one;
fixed constexpr max_acceleration = 5 * fixed_one;

int constexpr max_hole_position = ttn_height_sprites - ttn_hole_size;


void ttn_game_init(struct ttn_game *game)
{
    int constexpr initial_hero_x = -ttn_sprite_size;
    int constexpr initial_hero_y = ttn_height / 2 - ttn_sprite_size / 2;

    *game = (struct ttn_game) {
        .hole_positions = {
            rand() % max_hole_position,
            rand() % max_hole_position,
            rand() % max_hole_position,
            rand() % max_hole_position,
        },

        .hero_x = initial_hero_x,
        .hero_y = initial_hero_y,

        .old_hero_x = initial_hero_x,
        .old_hero_y = initial_hero_y,

        .hero_vx = vx,
        .hero_vy = 0,
    };
}


static fixed get_acceleration(fixed joystick_value)
{
    fixed a = mulx(joystick_value, max_acceleration);

    if (abs(a) < max_friction)
    {
        a = 0;
    }
    else
    {
        fixed friction = max_friction;
        if (a < 0)
        {
            friction = -friction;
        }

        a -= friction;
    }

    return a;
}


static void move_hero(struct ttn_game *game, fixed joystick_value)
{
    fixed a = get_acceleration(joystick_value);
    game->hero_vy += mulx(a, ttn_time_step);

    game->hero_x += roundx(mulx(game->hero_vx, ttn_time_step));
    game->hero_y += roundx(mulx(game->hero_vy, ttn_time_step));
}


static bool check_pillar_collision(struct ttn_game *game, int pillar_column)
{
    int hero_left = game->hero_x;
    int hero_right = game->hero_x + ttn_sprite_size;
    int hero_top = game->hero_y;
    int hero_bottom = game->hero_y + ttn_sprite_size;

    int pillar_left = ttn_pillar_columns[pillar_column] * ttn_sprite_size;
    int pillar_right = pillar_left + ttn_sprite_size;

    if (hero_right <= pillar_left || hero_left >= pillar_right)
    {
        return false;
    }

    int hole_top = game->hole_positions[pillar_column] * ttn_sprite_size;
    int hole_bottom = hole_top + ttn_hole_size * ttn_sprite_size;

    if (hero_top >= hole_top && hero_bottom <= hole_bottom)
    {
        return false;
    }

    return true;
}


static enum ttn_game_verdict analyze_collisions(struct ttn_game *game)
{
    for (int i = 0; i < 4; i++)
    {
        if (check_pillar_collision(game, i))
        {
            return TTN_GAME_VERDICT_COLLIDED;
        }
    }

    // The hero doesn't have to go all the way through the last pillar's hole.
    // It is enough to just barely go inside.
    int last_pillar_x = ttn_pillar_columns[3] * ttn_sprite_size;
    if (game->hero_x + ttn_sprite_size > last_pillar_x)
    {
        return TTN_GAME_VERDICT_COMPLETED;
    }

    return TTN_GAME_VERDICT_PLAYING;
}


enum ttn_game_verdict ttn_game_update(struct ttn_game *game, fixed joystick_value)
{
    game->old_hero_x = game->hero_x;
    game->old_hero_y = game->hero_y;

    move_hero(game, joystick_value);

    return analyze_collisions(game);
}
