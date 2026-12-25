#ifndef _SYSTICK_H
#define _SYSTICK_H
#include <stdint.h>
// systick timer setup and handler
void init_systick_timer(uint32_t time_ms);
void disable_systick_timer(void);
void enable_systick_timer(void);

void SysTick_Handler(void);

uint32_t get_current_ticks(void);

#endif
