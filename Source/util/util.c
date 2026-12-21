#include "util.h"
#include "timer.h"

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
