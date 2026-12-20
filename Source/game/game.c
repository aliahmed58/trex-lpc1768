#include "game.h"
#include "GLCD.h"
#include <stdint.h>
#include <stdio.h>

// signal used throughout the game initalized
volatile uint32_t int0_pressed = 0;
volatile uint32_t key1_pressed = 0;
volatile uint32_t key2_pressed = 0;
// game time starts with 10s
volatile uint32_t game_time_s = 10;
volatile uint32_t frame_pending = 0;

// trex character
static const uint16_t dino[DINO_W * DINO_H] = {
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0,      0x4208, 0x4208, 0,      0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0,      0,      0,      0,      0,
    0,      0,      0,      0,      0,      0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,      0,      0,
    0,      0,      0,      0,      0,      0,      0,      0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,      0,
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0,      0,      0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0,      0,      0,      0,      0,      0,
    0,      0,      0,      0,      0,      0,      0x4208, 0x4208, 0x4208,
    0x4208, 0,      0,      0,      0,      0,      0,      0x4208, 0,
    0,      0,      0,      0,      0,      0,      0,      0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0,      0,      0,      0,      0,      0,
    0x4208, 0,      0,      0,      0,      0,      0,      0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0,      0,      0,      0,      0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0,      0,      0,      0,      0x4208, 0x4208, 0x4208, 0,      0,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0,      0x4208, 0,      0,      0,      0,      0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0,      0,      0,      0,      0,      0,      0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0,      0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,      0,      0,      0,
    0,      0,      0,      0,      0,      0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,      0,
    0,      0,      0,      0,      0,      0,      0,      0,      0x4208,
    0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0,
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208, 0x4208,
    0x4208, 0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0,      0,      0,      0x4208, 0x4208, 0x4208, 0,
    0x4208, 0x4208, 0,      0,      0,      0,      0,      0,      0,
    0,      0,      0,      0,      0,      0,      0,      0x4208, 0x4208,
    0,      0,      0x4208, 0x4208, 0,      0,      0,      0,      0,
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0x4208, 0x4208, 0,      0,      0x4208, 0x4208, 0,      0,      0,
    0,      0,      0,      0,      0,      0,      0,      0,      0,
    0,      0,      0x4208, 0x4208, 0x4208, 0,      0,      0x4208, 0x4208,
    0x4208, 0,      0,      0,      0,      0,      0,      0,
};

static void clear_screen(void) { LCD_Clear(White); }

static void draw_background(void) {
  LCD_DrawLine(0, MAX_Y - 20, MAX_X - 1, MAX_Y - 20, Black);
}

static void draw_status_bar(const GameState *state) {
  uint32_t starting_xpos = 10;
  char buffer[12] = "";
  const uint32_t buffer_size = sizeof(buffer);

  sprintf(buffer, "score: %d", state->score);
  GUI_Text(10, 20, (uint8_t*) buffer, Black, White);
  starting_xpos += buffer_size;

  sprintf(buffer, "bonus: %d", state->multiplier);
  GUI_Text(starting_xpos, 20, (uint8_t*)buffer, Black, White);
  starting_xpos += buffer_size;

  starting_xpos = 10;
  sprintf(buffer, "time: %d", state->game_time);
  GUI_Text(starting_xpos, 40, (uint8_t*)buffer, Black, White);
  starting_xpos += buffer_size;

  sprintf(buffer, "best: %d", state->best_score);
  GUI_Text(starting_xpos, 40, (uint8_t*)buffer, Black, White);
}

static void draw_player(const TrexState *trex) {
  uint32_t i, j;
  for (i = 0; i < DINO_H; i++) {
    for (j = 0; j < DINO_W; j++) {
      const uint16_t pixel = dino[i * DINO_W + j];
      if (pixel == 0)
        continue;
      uint8_t l, m;
      for (l = 0; l < SCALE; l++) {
        for (m = 0; m < SCALE; m++) {
          LCD_SetPoint(trex->x_pos + ((uint16_t)(j * SCALE) + m),
                       trex->y_pos + ((uint16_t)(i * SCALE) + l), pixel);
        }
      }
    }
  }
}

void draw_frame(const GameState *state, const TrexState *trex,
                const Obstacle *obstacles, uint32_t obstacles_len) {

  draw_background();
  draw_status_bar(state);
  draw_player(trex);
}
