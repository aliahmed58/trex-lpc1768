#include "game.h"
#include "LPC17xx.h"
#include "lcd.h"
#include "timer.h"
#include "util.h"
#include <stdint.h>
#include <stdio.h>

#define UI_X_POS ((uint16_t)((SCREEN_WIDTH / 2U) - 110U))
#define UI_Y_START 100U
#define UI_LINE_STEP 20U
#define UI_FONT_H 12U /* adjust to match LCD_BlitString glyph height */

// signal used throughout the game initalized
volatile uint32_t int0_pressed = 0;
volatile uint32_t key1_pressed = 0;
volatile uint32_t key2_pressed = 0;
// game time starts with 10s
volatile int game_time_s = 10;
volatile uint32_t game_speed = 10;
volatile uint32_t frame_pending = 0;

// spritesheet clippings
const SpriteRect obstacle_low = {.w = 16, .h = 31, .x = 99, .y = 9};
const SpriteRect obstacle_high = {.w = 24, .h = 46, .x = 116, .y = 9};

const SpriteRect cat_run1 = {.w = CAT_W, .h = CAT_H, .x = 0, .y = 18};
const SpriteRect cat_run2 = {.w = CAT_W, .h = CAT_H, .x = 33, .y = 18};
const SpriteRect cat_run3 = {.w = CAT_W, .h = CAT_H, .x = 66, .y = 18};
const SpriteRect cat_run4 = {.w = CAT_W, .h = CAT_H, .x = 66, .y = 41};

const SpriteRect cat_idle1 = {.w = CAT_W, .h = CAT_H, .x = 0, .y = 41};
const SpriteRect cat_idle2 = {.w = CAT_W, .h = CAT_H, .x = 33, .y = 41};

const SpriteRect cat_anims[4] = {
    cat_run1,
    cat_run2,
    cat_run3,
    cat_run4,
};

static void clear_screen(void) { LCD_Clear(White); }

void draw_ground(void) {
  LCD_BlitHorizontalLine(0, SCREEN_WIDTH - 1, GROUND_Y);
}

static void draw_status_bar(const GameState *state) {
  char buffer[48];
  sprintf(buffer, "score %-5u bonus %u", state->score, state->multiplier);
  LCD_BlitString(10, 20, buffer);
  sprintf(buffer, "best %-5u time %03u", state->best_score, state->game_time);
  LCD_BlitString(10, 40, buffer);
}

static void draw_entity(Entity *entity) {
  // blit on new pos
  LCD_BlitSprite(entity->x_pos, entity->y_pos, &entity->rect, 0);
  int ox = entity->old_x_pos;
  int oy = entity->old_y_pos;
  int w = (int)entity->rect.w;
  int h = (int)entity->rect.h;
  int nx = entity->x_pos;
  int ny = entity->y_pos;
  // remove from old pos
  LCD_ClearExposed(ox, oy, w, h, nx, ny, w, h);
  entity->old_x_pos = nx;
  entity->old_y_pos = ny;
}

static void draw_ui(void) {
  uint16_t x_pos = UI_X_POS;
  uint16_t y_pos = UI_Y_START;

  LCD_BlitString(x_pos, y_pos, "welcome to catrex");

  y_pos += UI_LINE_STEP;
  LCD_BlitString(x_pos, y_pos, "INT0 to start");

  y_pos += UI_LINE_STEP;
  LCD_BlitString(x_pos, y_pos, "KEY1 to pause or play");

  y_pos += UI_LINE_STEP;
  LCD_BlitString(x_pos, y_pos, "KEY2 to jump");
}

static void draw_game_over(void) {
  static const uint16_t text_h = (uint16_t)CHAR_H;
  static const uint16_t text_w = 9U * CHAR_W + 8U * CHAR_GAP;
  static const uint16_t text_x = (uint16_t)((SCREEN_WIDTH - text_w) / 2U);
  static const uint16_t text_y = (uint16_t)((SCREEN_HEIGHT - text_h) / 2U);

  LCD_ClearRect(text_x - 16, text_y - 12, text_w + 32, text_h + 24);
  LCD_BlitString(text_x, text_y, "GAME OVER");
}

void clear_ui(void) {
  uint16_t h = (3U * UI_LINE_STEP) + UI_FONT_H;
  LCD_ClearRect(UI_X_POS, UI_Y_START, SCREEN_WIDTH - UI_X_POS, h);
}

static void draw_obstacles(Obstacle *obstacles, uint32_t obstacles_len) {
  uint32_t i;
  for (i = 0; i < obstacles_len; i++) {
    // see if in screen
    int x_pos = obstacles[i].entity.x_pos;
    int w = (int)obstacles[i].entity.rect.w;
    if (obstacles[i].is_active) {
      draw_entity(&obstacles[i].entity);
    }
  }
}

void draw_frame(const GameState *state, TrexState *trex, Obstacle *obstacles,
                uint32_t obstacles_len) {
  if (state->state == READY) {
    draw_ui();
  }
  if (state->state == LOST) {
    draw_game_over();
  }
  draw_status_bar(state);
  // draw player
  draw_entity(&trex->entity);
  if (state->state == PLAYING) {
    draw_obstacles(obstacles, obstacles_len);
  }
}

void game_play(GameState *state) {
  // change state
  state->state = PLAYING;
  // enable timer 0
  enable_timer(LPC_TIM0);
  // reset btn states
  reset_btn_states();
}

void game_pause(GameState *state) {
  // change state
  state->state = PAUSED;
  // disable timer 0
  disable_timer(LPC_TIM0);
  // reset btn states
  reset_btn_states();
}

void trex_movement(TrexState *trex) {
  // set old x,y as curr
  trex->entity.old_x_pos = trex->entity.x_pos;
  trex->entity.old_y_pos = trex->entity.y_pos;

  // apply velocities and gravity
  trex->entity.x_pos += trex->entity.x_vel;
  trex->entity.y_pos += trex->entity.y_vel;
  trex->entity.y_vel += GRAVITY;

  if (trex->entity.x_pos < 0)
    trex->entity.x_pos = 0;
  if (trex->entity.x_pos + trex->entity.rect.w >= SCREEN_WIDTH)
    trex->entity.x_pos = SCREEN_WIDTH - trex->entity.rect.w;

  if (trex->entity.y_pos < 0)
    trex->entity.y_pos = 0;

  if (trex->entity.y_pos + trex->entity.rect.h > GROUND_Y) {
    trex->entity.y_pos = GROUND_Y - trex->entity.rect.h;
    trex->entity.y_vel = 0;
    trex->jumps = 0;
  }
}

void trex_jump(TrexState *trex) {
  if (trex->jumps < 2) {
    trex->entity.y_vel -= 10;
    trex->jumps++;
  }
}

// main game logic
// obstacles
static void gen_obstacles(Obstacle obstacles[], uint32_t obstacles_len) {
  uint32_t i;
  int last_x_pos = obstacles[0].entity.x_pos;
  for (i = 0; i < obstacles_len; i++) {
    Obstacle *obs = &obstacles[i];
    int w = (int)obs->entity.rect.w;
    // generate if out of screen
    if (!obs->is_active) {
      int new_x;
      if (last_x_pos < 0) {
        new_x = SCREEN_WIDTH - 1;
        obs->is_active = 1;
      } else {
        unsigned min_x = (unsigned)(last_x_pos + 50 * game_speed);
        unsigned max_x = (unsigned)(last_x_pos + 100 * game_speed);
        new_x = (int)lfsr_rand(min_x, max_x);
      }
      obs->entity.x_pos = new_x;
      obs->entity.old_x_pos = new_x;
      obs->entity.x_vel = -(int)game_speed;
    }
    last_x_pos = obs->entity.x_pos;
  }
}

static void move_obstacles(Obstacle obstacles[], uint32_t obstacles_len) {
  uint32_t i;
  int w;
  for (i = 0; i < obstacles_len; i++) {
    // only move if x_pos >= 0;
    Obstacle *obs = &obstacles[i];
    w = (int)obs->entity.rect.w;
    if (obs->entity.x_pos >= 0 || (obs->entity.x_pos + w) > 0) {
      obs->entity.old_x_pos = obs->entity.x_pos;
      obs->entity.x_pos += obs->entity.x_vel;
    } else {
      obs->is_active = 0;
    }
  }
};

void init_obstacles(Obstacle *obstacles, uint32_t len) {
  uint32_t i;
  for (i = 0U; i < len; i++) {
    Obstacle obstacle = {0};
    obstacle.is_active = 0;
    obstacle.is_scored = 0;
    obstacle.entity.old_x_pos = -100;
    obstacle.entity.x_pos = -100;
    obstacle.entity.x_vel = -game_speed;
    obstacle.entity.rect = (i % 2U == 0U) ? obstacle_high : obstacle_low;
    obstacle.entity.y_pos = (GROUND_Y - obstacle.entity.rect.h);
    obstacle.entity.old_y_pos = (GROUND_Y - obstacle.entity.rect.h);
    obstacles[i] = obstacle;
  }
}

static uint8_t detect_collision(GameState *game_state, TrexState *trex_state,
                                Obstacle *obstacles, uint32_t obstacles_len) {
  uint32_t i;
  int32_t r1x, r1y, r1w, r1h;
  r1x = trex_state->entity.x_pos;
  r1y = trex_state->entity.y_pos;
  r1h = (int32_t)trex_state->entity.rect.h;
  r1w = (int32_t)trex_state->entity.rect.w;

  for (i = 0; i < obstacles_len; i++) {
    int32_t r2x, r2y, r2w, r2h;
    Obstacle *obs = &obstacles[i];
    if (!obs->is_active) {
      continue;
    }

    r2x = obs->entity.x_pos;
    r2y = obs->entity.y_pos;
    r2w = (int32_t)obs->entity.rect.w;
    r2h = (int32_t)obs->entity.rect.h;

    // check collision
    if (r1x + r1w > r2x && r1x < r2x + r2w && r1y + r1h > r2y &&
        r1y < r2y + r2h) {
      return 1;
    } // otherwise if r1x + r1w > r2x, score
    else if (!obs->is_scored && (r1x + r1w > r2x)) {
      obs->is_scored = 1;
      game_state->score += 10U * game_state->multiplier;
    }
  }
  return 0;
}

void game_update(GameState *state, TrexState *trex_state, Obstacle obstacles[],
                 uint32_t obstacles_len) {
  // update game time
  state->game_time = game_time_s;
  // if collision or time up = lost
  if (state->game_time <= 0 ||
      detect_collision(state, trex_state, obstacles, obstacles_len)) {
    // disable and reset timer
    reset_game_timer();
    sys_reset(state, obstacles, obstacles_len);
    game_time_s = state->game_time;
    // start game over screen timer
    start_oneoff_timer(2);
    return;
  }
  // state->state = READY;
  // handle movement
  trex_movement(trex_state);
  // update animations
  if (trex_state->jumps >= 1) {
    trex_state->entity.rect = cat_idle1;
  } else {
    trex_state->anim_ctr++;
    trex_state->entity.rect = cat_anims[(trex_state->anim_ctr) & 3];
  }
  gen_obstacles(obstacles, obstacles_len);
  move_obstacles(obstacles, obstacles_len);
}
