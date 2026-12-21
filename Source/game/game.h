#ifndef _GAME_H
#define _GAME_H

#include <stdint.h>

#define BACKGROUND_COLOR 0xF444

#define DINO_W 21
#define DINO_H 21
#define DINO_RUN 0
#define DINO_IDLE 2
#define SCALE 1.5

#define CHAR_H 8
#define CHAR_W 8
#define MAX_SPRITE_W 30

#define SCREEN_WIDTH 260
#define SCREEN_HEIGHT 300

// offsets and w, h of sprite
typedef struct {
  uint16_t x;
  uint16_t y;
  uint16_t w;
  uint16_t h;
} SpriteRect;

typedef enum {
  PLAYING = 0,
  PAUSED = 1,
  READY = 2,
} STATE;

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT,
  NONE,
} JOYSTICK;

typedef struct {
  STATE    state; // game state
  uint32_t score; // player score
  uint32_t best_score;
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

// draw frame
void draw_frame(const GameState *state, const TrexState *trex,
                const Obstacle obstacles[], uint32_t obstacles_len);

#endif
