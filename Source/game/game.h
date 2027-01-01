#ifndef _GAME_H
#define _GAME_H

#include <stdint.h>

// colors
#define BACKGROUND_COLOR 0xFFFF
#define FG_COLOR 0x0000
#define LINE_COLOR 0x001F

#define CAT_W 32
#define CAT_H 22

#define DINO_W 31
#define DINO_H 32

#define CHAR_H 8
#define CHAR_W 8
#define CHAR_GAP 2
#define MAX_SPRITE_W MAX_X

#define SCREEN_WIDTH MAX_X
#define SCREEN_HEIGHT MAX_Y

#define GRAVITY 1.2
#define GROUND_Y (SCREEN_HEIGHT - 20)

// game over text calculations
#define GAME_OVER_TEXT      "GAME OVER"
#define GAME_OVER_TEXT_H    (CHAR_H)
#define GAME_OVER_TEXT_W    (9U * (CHAR_W) + 8U * (CHAR_GAP))
#define GAME_OVER_TEXT_X    (((SCREEN_WIDTH) - GAME_OVER_TEXT_W) / 2U)
#define GAME_OVER_TEXT_Y    (((SCREEN_HEIGHT) - GAME_OVER_TEXT_H) / 2U)

#define GAME_OVER_PAD_X     16
#define GAME_OVER_PAD_Y     12
#define GAME_OVER_BOX_X     ((int)GAME_OVER_TEXT_X - GAME_OVER_PAD_X)
#define GAME_OVER_BOX_Y     ((int)GAME_OVER_TEXT_Y - GAME_OVER_PAD_Y)
#define GAME_OVER_BOX_W     ((int)GAME_OVER_TEXT_W + GAME_OVER_PAD_X * 2)
#define GAME_OVER_BOX_H     ((int)GAME_OVER_TEXT_H + GAME_OVER_PAD_Y * 2)

// offsets and w, h of sprite on spritesheet
typedef struct {
  uint16_t x;
  uint16_t y;
  uint16_t w;
  uint16_t h;
} SpriteRect;

// every drawable entity
typedef struct {
  SpriteRect rect;
  int x_pos;
  int y_pos;
  int old_x_pos;
  int old_y_pos;
  int x_vel;
  int y_vel;
} Entity;

typedef enum {
  PLAYING = 0,
  PAUSED = 1,
  READY = 2,
  LOST = 3,
} STATE;

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT,
  NONE,
} JOYSTICK;

typedef struct {
  STATE state;    // game state
  uint32_t score; // player score
  uint32_t best_score;
  int game_time; // game time max 10s
  uint32_t running_speed;
  uint8_t multiplier; // multiplier, default x1, max x3
  uint8_t joystick_bonus_active;
  JOYSTICK curr_joystick;
} GameState;

typedef struct {
  Entity entity;
  uint32_t anim_ctr;
  uint8_t jumps; // no. of consecutive jumps | max 2
} TrexState;

typedef enum {
  LOW,
  HIGH,
} Obstacle_TYPE;

typedef struct {
  Entity entity;
  Obstacle_TYPE type;
  uint8_t is_active;
  uint8_t is_scored;
} Obstacle;

// sprite sheet clippings
extern const SpriteRect cat_run1;
extern const SpriteRect cat_run2;
extern const SpriteRect cat_run3;
extern const SpriteRect cat_run4;
extern const SpriteRect cat_idle1;
extern const SpriteRect cat_idle2;
extern const SpriteRect obstacle_high;
extern const SpriteRect obstacle_low;
extern const SpriteRect cat_anims[4];

// control variables that handlers will update so we can do our logic
// disable everything except key1
extern volatile uint32_t int0_pressed;
extern volatile uint32_t key1_pressed;
extern volatile uint32_t key2_pressed;
// timer will update this value
extern volatile int game_time_s;
extern volatile uint32_t frame_pending;
extern volatile uint32_t game_speed;


// draw frame
void draw_frame(const GameState *state, TrexState *trex, Obstacle obstacles[],
                uint32_t obstacles_len);
void draw_ground(void);
void clear_ui(void);

void trex_movement(TrexState *trex);
void trex_jump(TrexState *trex);

void init_obstacles(Obstacle obstacles[], uint32_t len);

void game_play(GameState *state);
void game_pause(GameState *state);
void game_update(GameState *state, TrexState *trex_state, Obstacle obstacles[],
                 uint32_t obstacles_len);

#endif
