#ifndef _GAME_H
#define _GAME_H

#include <stdint.h>

#define BACKGROUND_COLOR 0xF444

#define DINO_W 20
#define DINO_H 22
#define SCALE 1.5

#define SCREEN_WIDTH 100
#define SCREEN_HEIGHT 100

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
  NONE,
} JOYSTICK;

typedef struct {
  STATE    state;     // game state
  uint32_t score;     // player score
  uint32_t game_time; // game time max 10s
  uint32_t running_speed;
  uint8_t  multiplier; // multiplier, default x1, max x3
  uint8_t  joystick_bonus_active;
  JOYSTICK curr_joystick;
} GameState;

typedef struct {
  uint16_t x_pos;
  uint16_t y_pos;
  uint8_t  jumps; // no. of consecutive jumps | max 2
} TrexState;

typedef enum {
  LOW,
  HIGH,
} Obstacle_TYPE;

typedef struct {
  uint16_t      x_pos;
  uint16_t      y_pos;
  Obstacle_TYPE type;

} Obstacle;

// control variables that handlers will update so we can do our logic
// disable everything except key1
extern volatile uint32_t int0_pressed;
extern volatile uint32_t key1_pressed;
extern volatile uint32_t key2_pressed;
// timer will update this value
extern volatile uint32_t game_time_s;
extern volatile uint32_t frame_pending;

// util functions for setting up the main loop
// clears screen
void clear_screen(void);
// draw background, and line
void draw_background(void);
// draw status bar
void draw_status_bar(const GameState *state);
// draw player
void draw_player(const TrexState *trex);
// draw Obstacles, array of them probably 2 at a time
void draw_obstacles(const Obstacle obstacles[], uint32_t len);

#endif
