#ifndef _GAME_H
#define _GAME_H

#include <stdint.h>

typedef enum {
    READY,
    PLAYING,
    PAUSED,
} STATE;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
} JOYSTICK;

typedef struct {
    STATE       state; // game state
    uint32_t    score; // player score
    uint32_t    game_time; // game time max 10s
    uint32_t    running_speed;
    uint8_t     multiplier; // multiplier, default x1, max x3
    uint8_t     joystick_bonus_active;
    JOYSTICK    curr_joystick;
} game_state;

typedef struct {
    uint32_t x_pos;
    uint32_t y_pos;
    uint8_t jumps; // no. of consecutive jumps | max 2
} trex_state;

#endif