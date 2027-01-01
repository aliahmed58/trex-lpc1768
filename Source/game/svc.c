#include "svc.h"
#include "game.h"

static void sys_reset_impl(uint32_t a0, uint32_t a1, uint32_t a2) {
  GameState* game_state = (GameState*) a0;
  Obstacle* obstacles = (Obstacle*) a1;
  uint32_t obstacles_idx = a2 - 1;
  // check if greater than high score
  if (game_state->score > game_state->best_score) {
    game_state->best_score = game_state->score;
  }
  // reset everything
  game_state->score = 0;
  game_state->state = READY;
  game_state->curr_joystick = NONE;
  game_state->multiplier = 1;
  game_state->game_time = 10;

  // TODO: reset obstacles too
  while (obstacles_idx >= 0) {
    obstacles[obstacles_idx].is_active = 0;
    obstacles[obstacles_idx].entity.x_pos = -400;
    obstacles[obstacles_idx].entity.old_x_pos = -400;
    obstacles_idx --;
  }
}

void svc_handler(uint32_t *frame) {
  uint8_t svc_no = ((uint8_t *) frame[6])[-2];
  // svc 1 is our reset call
  if (svc_no == SYS_RESET) {
    sys_reset_impl(frame[0], frame[1], frame[2]);
  }
}
