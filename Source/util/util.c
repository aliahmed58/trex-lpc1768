#include "util.h"
#include "timer.h"

void init_timers(void) {
  // 1s timer to count game time
  // TODO configure mr0 mr1 and mcr
  TimerSt timer0 = {
    .timer = LPC_TIM0,
    .mr0   = 100,
    .mr1   = 100,
    .mcr   = 0x3,
    .pclk  = 0,
  };
  init_timer(&timer0);
}
