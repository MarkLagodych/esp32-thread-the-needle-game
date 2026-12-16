#ifndef TTN_GAME_H
#define TTN_GAME_H


#include "utils.h"


/** The display width in pixels */
int constexpr ttn_width = 128;

/** The display height in pixels */
int constexpr ttn_height = 64;

/** The frame step in seconds */
fixed constexpr ttn_time_step = FIXED(0, 16); // 0.016 s

int constexpr ttn_pillar_count = 4;

/** The X coordinates of the pillars, measured in sprites */
int constexpr ttn_pillar_columns[ttn_pillar_count] = { 3, 7, 11, 15 };

/** The Y height of each hole, measured in sprites */
int constexpr ttn_hole_size = 2;

/** Width and height of each sprite, measured in pixels */
int constexpr ttn_sprite_size = 8;

/** The width of the display in sprites */
int constexpr ttn_width_sprites = ttn_width / ttn_sprite_size;
/** The height of the display in sprites */
int constexpr ttn_height_sprites = ttn_height / ttn_sprite_size;

enum ttn_game_verdict
{
    TTN_GAME_VERDICT_PLAYING,
    TTN_GAME_VERDICT_COLLIDED,
    TTN_GAME_VERDICT_COMPLETED,
};


struct ttn_game
{
    /** The Y coordinates of the holes, measured in sprites */
    int hole_positions[ttn_pillar_count];

    // The internal real hero position used in math
    fixed real_hero_x;
    fixed real_hero_y;

    // The hero display position, measured in pixels
    int hero_x;
    int hero_y;

    // Hero display position in the previous frame
    int old_hero_x;
    int old_hero_y;

    // Hero velocity
    fixed hero_vx;
    fixed hero_vy;

    // The position of the target -- the portal that leads to the next level
    int target_x;
    int target_y;
};

void ttn_game_init(struct ttn_game *game);

enum ttn_game_verdict ttn_game_update(struct ttn_game *game, fixed joystick_value);


#endif
