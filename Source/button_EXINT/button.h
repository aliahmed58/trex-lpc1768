#ifndef _BUTTON_H
#define _BUTTON_H

// init buttons and enable irq
// call this first before init
void set_modes(void);
void init_int0(void);
void init_key1(void);
void init_key2(void);

// handlers
void EINT0_IRQHandler(void);
void EINT1_IRQHandler(void);
void EINT2_IRQHandler(void);

#endif
