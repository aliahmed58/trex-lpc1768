#include "game.h"
#include "GLCD.h"
#include "sprite.h"
#include <stdint.h>
#include <stdio.h>

// signal used throughout the game initalized
volatile uint32_t int0_pressed = 0;
volatile uint32_t key1_pressed = 0;
volatile uint32_t key2_pressed = 0;
// game time starts with 10s
volatile uint32_t game_time_s = 10;
volatile uint32_t frame_pending = 0;

// spritesheet clippings
const SpriteRect trex_run1 = {
  .w = DINO_W,
  .h = DINO_H,
  .x = 101,
  .y = 10
}; 

const SpriteRect trex_run2 = {
  .w = DINO_W,
  .h = DINO_H,
  .x = 133,
  .y = 10
}; 

const SpriteRect trex_idle = {
  .w = DINO_W,
  .h = DINO_H,
  .x = 165,
  .y = 10
}; 

const SpriteRect trex_anims[2] = {
  trex_run1, trex_run2
};

const SpriteRect obstacle_high = {
  .w = 15,
  .h = 33,
  .x = 198,
  .y = 10,
};

const SpriteRect obstacle_low = {
  .w = 23,
  .h = 46,
  .x = 214,
  .y = 10,
};

static void clear_screen(void) { LCD_Clear(White); }

static void draw_background(void) {
  LCD_DrawLine(0, MAX_Y - 20, MAX_X - 1, MAX_Y - 20, Black);
}

static void draw_status_bar(const GameState *state) {
  char buffer[48]; 
  sprintf(buffer, "score %-5d bonus %d", state->score, state->multiplier); 
  LCD_BlitString(10, 20, buffer);
  sprintf(buffer, "time %03d best %d", state->game_time, state->best_score); 
  LCD_BlitString(10, 40, buffer);
}

static void draw_entity(const Entity *entity) {
  // remove from old pos
  LCD_BlitSprite(entity->old_x_pos, entity->old_y_pos, &entity->rect, SPRITE_SHEET_CHROMA_KEY);
  // blit on new pos
  LCD_BlitSprite(entity->x_pos, entity->y_pos, &entity->rect, 0xFFFF);
}

void draw_frame(const GameState *state, const TrexState *trex,
                const Obstacle *obstacles, uint32_t obstacles_len) {

  draw_background();
  draw_status_bar(state);
  draw_entity(&trex->entity);
}
