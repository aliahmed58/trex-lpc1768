#ifndef _MY_UTIL_H
#define _MY_UTIL_H

// button configuraitons
#include "game.h"
#define BTN_INT0_POS  20U
#define BTN_INT0_MASK (3U << BTN_INT0_POS)
#define BTN_INT0_01 (1U << BTN_INT0_POS)

#define BTN_KEY1_POS  22U
#define BTN_KEY1_MASK (3U << BTN_KEY1_POS)
#define BTN_KEY1_01 (1U << BTN_KEY1_POS)

#define BTN_KEY2_POS  24U
#define BTN_KEY2_MASK (3U << BTN_KEY2_POS)
#define BTN_KEY2_01 (1U << BTN_KEY2_POS)

#define BTNS_EXTMODE 0x7
#define BTNS_EXTPOLAR 0x0

// timer configuration
// power control pin for timers
#define PCONP_TIM0 (1U << 1)
#define PCONP_TIM1 (1U << 2)
#define PCONP_TIM2 (1U << 22)
#define PCONP_TIM3 (1U << 23)

// clock setup for timers
// PCLK_SEL0
#define PCLK_TIM0_POS 2U
#define PCLK_TIM0_MASK (3U << PCLK_TIM0_POS)
#define PCLK_TIM1_POS 4U
#define PCLK_TIM1_MASK (3U << PCLK_TIM1_POS)
// PCLK_SEL1
#define PCLK_TIM2_POS 12U
#define PCLK_TIM2_MASK (3U << PCLK_TIM2_POS)
#define PCLK_TIM3_POS 14U
#define PCLK_TIM3_MASK (3U << PCLK_TIM3_POS)

// peripheral priorities, only applicable when peripherals are initalized
// TIMERs
#define TIMER0_PRIO 4
#define TIMER1_PRIO 5
#define TIMER2_PRIO 6
#define TIMER3_PRIO 7

// buttons EINT0, EINT1, EINT2
#define INT0_PRIO 4
#define KEY1_PRIO 4
#define KEY2_PRIO 4

// joystick is polled, so we just enable disable functionality from here
#define JOYSTICK_ENABLED 0

// tick time in miliseconds using the systick timer
#define TICK_MS (1000U / 60)

#define MHz(x) ((uint32_t)(x) * 1000000u)
#define CEIL_DIV(x, y) (((x) + (y) - 1) / (y))

// ************************** helper functions **************************
// init all timers needed
void init_timers(void);
void reset_game_timer(void);

unsigned int lfsr_rand(unsigned int min_val, unsigned int max_val);

void reset_btn_states(void);

void sys_reset(GameState* game_state, Obstacle* obstacles, uint32_t obstacles_len);

#endif

