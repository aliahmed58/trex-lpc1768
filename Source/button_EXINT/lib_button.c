#include "button.h"
#include "LPC17xx.h"
#include "util.h"

extern volatile uint8_t down_INT0;
extern volatile uint8_t down_KEY1;
extern volatile uint8_t down_KEY2;

// initialization step, setting pins and enabling interrupts with prirotyt
void set_modes(void) {
  LPC_SC->EXTMODE = BTNS_EXTMODE; /* Level-sensitivity is selected for external interrupts */
  LPC_SC->EXTPOLAR = BTNS_EXTPOLAR; /* External interrupts are low-active or falling-edge sensitive */
}

void init_int0( void ) {
  LPC_PINCON->PINSEL4 &= ~BTN_INT0_MASK;
  LPC_PINCON->PINSEL4 |= BTN_INT0_01;

  NVIC_SetPriority(EINT0_IRQn, INT0_PRIO);
  NVIC_EnableIRQ(EINT0_IRQn);
}

void init_key1(void) {
  LPC_PINCON->PINSEL4 &= ~BTN_KEY1_MASK;
  LPC_PINCON->PINSEL4 |= BTN_KEY1_01; 

  NVIC_SetPriority(EINT1_IRQn, KEY1_PRIO);
  NVIC_EnableIRQ(EINT1_IRQn);
}

void init_key2(void) {
  LPC_PINCON->PINSEL4 &= ~BTN_KEY2_MASK;
  LPC_PINCON->PINSEL4 |= BTN_KEY2_01;   

  NVIC_SetPriority(EINT2_IRQn, KEY2_PRIO); 
  NVIC_EnableIRQ(EINT2_IRQn);     
}

// ********** handlers **********
void EINT0_IRQHandler(void) {
    NVIC_DisableIRQ(EINT0_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4 &= ~(BTN_INT0_MASK);     /* GPIO pin selection */
	down_INT0 = 1;
	LPC_SC->EXTINT = (1U << 0);     /* clear pending interrupt         */
}

void EINT1_IRQHandler(void) {
    NVIC_DisableIRQ(EINT1_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4 &= ~(BTN_KEY1_MASK);     /* GPIO pin selection */
	down_KEY1 = 1;
	LPC_SC->EXTINT = (1U << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler(void) { 
    NVIC_DisableIRQ(EINT2_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4 &= ~(BTN_KEY2_MASK);     /* GPIO pin selection */
	down_KEY2 = 1;
	LPC_SC->EXTINT = (1U << 2);     /* clear pending interrupt         */
}
