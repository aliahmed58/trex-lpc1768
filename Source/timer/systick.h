#ifndef _SYSTICK_H
#define _SYSTICK_H
#include <stdint.h>

extern volatile uint8_t frame_pending;

// systick timer setup and handler
void init_systick_timer(uint32_t time_ms);

void SysTick_Handler(void);

uint32_t get_current_ticks(void);

#endif
