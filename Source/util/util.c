#include "util.h"
#include "LPC17xx.h"
#include "timer.h"
#include "game.h"

void init_timers(void) {
  // 1s timer to count game time
  // TODO configure mr0 mr1 and mcr
  TimerSt timer0 = {
    .timer = LPC_TIM0,
    .mr0   = MHz(25u),
    .mr1   = 0,
    .mcr   = 0x3, // only reset and interrupt on mr0
    .pclk  = 0,
  };
  init_timer(&timer0);
}

void reset_game_timer(void) {
  reset_timer(LPC_TIM0);
  disable_timer(LPC_TIM0);
}

static unsigned char lfsr_state = 0x5A;

static unsigned char lfsr_step(unsigned char current_state, unsigned char *output_bit) {
    if (current_state == 0) {
        current_state = 0xA5; // Non-zero seed to avoid lock-up
    }
    *output_bit = current_state & 0x01;

    unsigned char feedback =
        (current_state ^ (current_state >> 2) ^ (current_state >> 3) ^ (current_state >> 4)) & 1u;

    unsigned char new_state = (unsigned char)(((current_state >> 1) & 0x7Fu) | (feedback << 7));
    return new_state;
}

static unsigned int lfsr_range(unsigned char *state, unsigned int min_val, unsigned int max_val) {
    unsigned char bit = 0;
    unsigned int span = max_val - min_val + 1u;

    // Collect enough bits for ranges larger than 1 byte
    unsigned int value = 0;
		int i;
    for (i = 0; i < 8; i++) {
        *state = lfsr_step(*state, &bit);
        value = (value << 1) | (unsigned int)bit;
    }

    return min_val + (value % span);
}

unsigned lfsr_rand(unsigned int min_val, unsigned int max_val) {
  return lfsr_range(&lfsr_state, min_val, max_val);
}

void reset_btn_states(void) {
  int0_pressed = 0;
  key1_pressed = 0;
  key2_pressed = 0;
}
