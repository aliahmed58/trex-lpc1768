#include "joystick.h"
#include "LPC17xx.h"

void joystick_init(void) {
  /* Joystick Select (P1.25) */
  LPC_PINCON->PINSEL3 &= ~(3U << 18);
  LPC_GPIO1->FIODIR &= ~(1U << 25);

  /* Joystick DOWN (P1.26) */
  LPC_PINCON->PINSEL3 &= ~(3U << 20);
  LPC_GPIO1->FIODIR &= ~(1U << 26);

  /* Joystick LEFT (P1.27) */
  LPC_PINCON->PINSEL3 &= ~(3U << 22);
  LPC_GPIO1->FIODIR &= ~(1U << 27);

  /* Joystick RIGHT (P1.28) */
  LPC_PINCON->PINSEL3 &= ~(3U << 24);
  LPC_GPIO1->FIODIR &= ~(1U << 28);

  /* Joystick UP (P1.29) */
  LPC_PINCON->PINSEL3 &= ~(3U << 26);
  LPC_GPIO1->FIODIR &= ~(1U << 29);
}

