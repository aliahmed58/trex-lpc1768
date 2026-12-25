#include "systick.h"
#include "LPC17xx.h"
#include "game.h"
#include "util.h"

#define CLOCK_SPEED MHz(100) 

static volatile uint32_t ticks = 0;

void init_systick_timer(uint32_t time_ms) {
  uint32_t reload_val = ((CLOCK_SPEED * time_ms) / 1000U) - 1;
  SysTick->LOAD = reload_val;
  SysTick->VAL = 0;
  SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk |
                  SysTick_CTRL_TICKINT_Msk;
}

void enable_systick_timer(void) {
  SysTick->VAL = 0;
  SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk |
                  SysTick_CTRL_TICKINT_Msk;
}

void disable_systick_timer(void) {
  SysTick->CTRL &= ~(SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_TICKINT_Msk);
}

// frames every 16ms (60fps)
void SysTick_Handler(void) {
  ticks += 1;
  frame_pending = 1;
}

uint32_t get_current_ticks(void) {
  return ticks;
}
