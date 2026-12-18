#ifndef __TIMER_H
#define __TIMER_H
#include "LPC17xx.h"
#include <stdint.h>

// timer struct so i can init any timer
typedef struct {
    LPC_TIM_TypeDef *timer; // pointer to the timer like lpc_tim1
    uint32_t        mr0; // mr0 value to set
    uint32_t        mr1; // mr1 value to set
    uint32_t        mcr; // the interrupts to set
    uint32_t        pclk;
} timer_st;

extern void init_timer(timer_st *t);
extern void reset_timer(LPC_TIM_TypeDef *timer);
extern void disable_timer(LPC_TIM_TypeDef *timer);
extern void enable_timer(LPC_TIM_TypeDef *timer);

/* IRQ_timer.c */
extern void TIMER0_IRQHandler (void);
extern void TIMER1_IRQHandler (void);

#endif /* end __TIMER_H */

