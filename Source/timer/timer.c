#include <stdint.h>
#include "timer.h"
#include "util.h"
#include "game.h"
#include "LPC17xx.h"

void enable_timer(LPC_TIM_TypeDef *timer) {

  timer->TCR = 1;
}

void disable_timer(LPC_TIM_TypeDef *timer) {
  timer->TCR = 0;
}

void reset_timer(LPC_TIM_TypeDef *timer) {
  timer->TCR |= (1U << 1);
  timer->TCR &= ~(1U << 1);
}

// enable PCONP bit based on timer pointer
static void enable_pconp(LPC_TIM_TypeDef* timer) {
  uint32_t or_val = 0;

  if (timer == LPC_TIM0) {
    or_val = PCONP_TIM0;
  }
  else if (timer == LPC_TIM1) {
    or_val = PCONP_TIM1;
  }
  else if (timer == LPC_TIM2) {
    or_val = PCONP_TIM2;
  }
  else if (timer == LPC_TIM3) {
    or_val = PCONP_TIM3;
  }
  LPC_SC->PCONP |= or_val;
}

static void set_pclk(LPC_TIM_TypeDef *timer, uint32_t mask) {
  const uint32_t val = mask & 0x3U;

  // 1. clear bits 2. set bits
  if (timer == LPC_TIM0) {
    // clear
    LPC_SC->PCLKSEL0 &= ~(PCLK_TIM0_MASK);
    LPC_SC->PCLKSEL0 |= (val << PCLK_TIM0_POS);
  }
  else if (timer == LPC_TIM1) {
    LPC_SC->PCLKSEL0 &= ~(PCLK_TIM1_MASK);
    LPC_SC->PCLKSEL0 |= (val << PCLK_TIM1_POS);
  }
  else if (timer == LPC_TIM2) {
    LPC_SC->PCLKSEL1 &= ~(PCLK_TIM2_MASK);
    LPC_SC->PCLKSEL1 |= (val << PCLK_TIM2_POS);
  }
  else if (timer == LPC_TIM3) {
    LPC_SC->PCLKSEL1 &= ~(PCLK_TIM3_MASK);
    LPC_SC->PCLKSEL1 |= (val << PCLK_TIM3_POS);
  }
}

// sets priority based on the defined values in util.h
static void set_nvic(LPC_TIM_TypeDef *timer) {
  if (timer == LPC_TIM0) {
    NVIC_SetPriority(TIMER0_IRQn, TIMER0_PRIO);
    NVIC_EnableIRQ(TIMER0_IRQn);
  }
  else if (timer == LPC_TIM1) {
    NVIC_SetPriority(TIMER1_IRQn, TIMER1_PRIO);
    NVIC_EnableIRQ(TIMER1_IRQn);
  }
  else if (timer == LPC_TIM2) {
    NVIC_SetPriority(TIMER2_IRQn, TIMER2_PRIO);
    NVIC_EnableIRQ(TIMER2_IRQn);
  }
  else if (timer == LPC_TIM3) {
    NVIC_SetPriority(TIMER3_IRQn, TIMER3_PRIO);
    NVIC_EnableIRQ(TIMER3_IRQn);
  }
}

void init_timer(TimerSt *t) {
  // Power: In the PCONP register (Table 46), set bits PCTIM0/1/2/3.
  enable_pconp(t->timer);
  // set clock divider 
  set_pclk(t->timer, t->pclk);

  // set mr0 and mr1
  t->timer->MR0 = t->mr0;
  t->timer->MR1 = t->mr1;
  t->timer->MCR = t->mcr;
  // set priority for timer and enable interrupts
  set_nvic(t->timer);
}


void TIMER0_IRQHandler(void) {
  // ack match register too
  if (game_time_s > 0) {
    game_time_s -= 1;
  }
  // have only set it for MR0 yet
  LPC_TIM0->IR = (1u << 0); /* clear interrupt flag */
  return;
}

static volatile uint8_t timer1_enabled = 0;
static volatile uint8_t timer1_flag = 0;

uint8_t timer1_done(void) {
  if (!timer1_flag) {
    return 0;
  }
  timer1_flag = 0;
  return 1;
}

int start_oneoff_timer(uint32_t time_s) {
  // if already running
  if (timer1_enabled == 1) {
    return -1;
  }
  
  // reset flag
  timer1_flag = 0;
  timer1_enabled = 1;
  uint32_t mr0_val = (uint32_t) (MHz(25u) * time_s);
  
  TimerSt timer1 = {
    .timer = LPC_TIM1,
    .mr0 = mr0_val,
    .mr1 = 0,
    .mcr = 0x7, // interrupt, reset and stop
    .pclk = 0,
  };
  init_timer(&timer1);
  reset_timer(LPC_TIM1);
  enable_timer(LPC_TIM1);
  return 1;
}

// this is being used as a one off timer
void TIMER1_IRQHandler(void) {
  LPC_TIM1->IR = 1; /* clear interrupt flag */
  timer1_flag = 1; 
  timer1_enabled = 0;
  return;
}

/******************************************************************************
**                            End Of File
*****************************/
