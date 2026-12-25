#include "game.h"
#include "LPC17xx.h"
#include "lcd.h"
#include "timer.h"
#include "util.h"
#include <stdint.h>
#include <stdio.h>

// signal used throughout the game initalized
volatile uint32_t int0_pressed = 0;
volatile uint32_t key1_pressed = 0;
volatile uint32_t key2_pressed = 0;
// game time starts with 10s
volatile uint32_t game_time_s = 10;
volatile uint32_t frame_pending = 0;
volatile uint32_t all_time_best = 0;

// spritesheet clippings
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

static void draw_background(void) {
  LCD_BlitHorizontalLine(0, SCREEN_WIDTH - 1, GROUND_Y);
}

static void draw_status_bar(const GameState *state) {
  char buffer[48];
  sprintf(buffer, "score %-5d bonus %d", state->score, state->multiplier);
  LCD_BlitString(10, 20, buffer);
  sprintf(buffer, "best %-5d time %03d", state->best_score, state->game_time);
  LCD_BlitString(10, 40, buffer);
}

static void draw_entity(Entity *entity) {
  // blit on new pos
  LCD_BlitSprite(entity->x_pos, entity->y_pos, &entity->rect, 0xFFFF);
  int ox = entity->old_x_pos;
  int oy = entity->old_y_pos;
  int w = (int) entity->rect.h; 
  int h = (int) entity->rect.w;
  int nx = entity->x_pos;
  int ny = entity->y_pos;
  // remove from old pos
  LCD_ClearExposed(ox, oy, w, h, nx, ny, w, h);
  entity->old_x_pos = nx;
  entity->old_y_pos = ny;
}

static void draw_ui(void) {
  uint16_t x_pos = (uint16_t)((SCREEN_WIDTH / 2) - 8);
  uint16_t y_pos = 40;
  const char* buffer = "welcome to catrex";
  LCD_BlitString(x_pos, y_pos, buffer);
  y_pos += 20;
  buffer = "INT0 to start";
  LCD_BlitString(x_pos, y_pos, buffer);
  buffer = "KEY1 to pause or play";
  y_pos += 20;
  LCD_BlitString(x_pos, y_pos, buffer);
  y_pos += 20;
  buffer = "KEY2 to jump";
  LCD_BlitString(x_pos, y_pos, buffer);
}

void draw_frame(const GameState *state, TrexState *trex,
                const Obstacle *obstacles, uint32_t obstacles_len) {

  if (state->state == PLAYING || state->state == PAUSED) {
    draw_background();
    draw_status_bar(state);
    draw_entity(&trex->entity);
  } else if (state->state == PAUSED) {
    draw_ui();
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

static void gen_obstacles(void);

static void move_obstacles(void);

void game_update(GameState *state, TrexState *trex_state) {
  // update game time
  state->game_time = game_time_s;
  // handle movement
  trex_movement(trex_state);
  // update animations
  if (trex_state->jumps >= 1) {
    trex_state->entity.rect = cat_idle1;
  } else {
    trex_state->anim_ctr ++;
    trex_state->entity.rect = cat_anims[(trex_state->anim_ctr >> 2) & 3];
  }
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
    trex->entity.y_vel = 0;
    trex->jumps = 0;
  }
}

void trex_jump(TrexState *trex) {
  if (trex->jumps < 2) {
    trex->entity.y_vel -= 5;
    trex->jumps++;
  }
}
