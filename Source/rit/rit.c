#include "rit.h"
#include "LPC17xx.h"
#include "util.h"
#include "game.h"

void enable_rit(void) {
  LPC_RIT->RICTRL |= (1 << 3);
  return;
}

void disable_rit(void) {
  LPC_RIT->RICTRL &= ~(1 << 3);
  return;
}

void reset_rit(void) {
  LPC_RIT->RICOUNTER = 0; // Set count value to 0
  return;
}

void init_rit(uint32_t RITInterval) {
  LPC_SC->PCLKSEL1 &= ~(3 << 26);
  LPC_SC->PCLKSEL1 |= (1 << 26); // RIT Clock = CCLK
  LPC_SC->PCONP |= (1 << 16);    // Enable power for RIT

  LPC_RIT->RICOMPVAL = RITInterval; // Set match value
  LPC_RIT->RICTRL = (1 << 1) |      // Enable clear on match
                    (1 << 2);       // Enable timer for debug
  LPC_RIT->RICOUNTER = 0;           // Set count value to 0

  NVIC_EnableIRQ(RIT_IRQn);
}

// ***************** handler *****************
volatile uint8_t down_INT0 = 0;
volatile uint8_t down_KEY1 = 0;
volatile uint8_t down_KEY2 = 0;

void RIT_IRQHandler(void) {

#if JOYSTICK_ENABLED == 1
  static int select = 0;
  static int joy_down = 0;
  static int left = 0;
  static int right = 0;
  static int up = 0;
  static int position = 0;

  /* Joystick Select (P1.25) */
  if ((LPC_GPIO1->FIOPIN & (1 << 25)) == 0) {
    /* joystick Select pressed */
    select++;
    if (select == 1) {
      /* your action here */
    }
  } else {
    select = 0;
  }

  /* Joystick UP (P1.29) */
  if ((LPC_GPIO1->FIOPIN & (1 << 29)) == 0) {
    /* Joytick UP pressed */
    up++;
    if (up == 1) {
      // action here
    }
  } else {
    up = 0;
  }

  /* Joystick DOWN (P1.26) */
  if ((LPC_GPIO1->FIOPIN & (1 << 26)) == 0) {
    joy_down++;
    if (joy_down == 1) {
      // action on down
    }
  } else {
    joy_down = 0;
  }

  /* Joystick LEFT (P1.27) */
  if ((LPC_GPIO1->FIOPIN & (1 << 27)) == 0) {
    left++;
    if (left) {
      // action on left
    }
  } else {
    left = 0;
  }

  /* Joystick RIGHT (P1.28) */
  if ((LPC_GPIO1->FIOPIN & (1 << 28)) == 0) {
    right++;
    if (right == 1) {
      // action on right
    }
  } else {
    right = 0;
  }
#endif

  // Debounce INT0 (P2.10)
  if (down_INT0 != 0) {
    if ((LPC_GPIO2->FIOPIN & (1 << 10)) == 0) {
      down_INT0++;
      if (down_INT0 == 2) {
        // action for INT0 here
        int0_pressed = 1;
      }
    } else {
      down_INT0 = 0;
      LPC_PINCON->PINSEL4 &= ~(BTN_INT0_MASK);
      LPC_PINCON->PINSEL4 |= BTN_INT0_01;
      LPC_SC->EXTINT = (1 << 0);
      NVIC_EnableIRQ(EINT0_IRQn);
    }
  }

  // Debounce KEY1 (P2.11)
  if (down_KEY1 != 0) {
    if ((LPC_GPIO2->FIOPIN & (1 << 11)) == 0) { // Still pressed (active-low)
      down_KEY1++;
      if (down_KEY1 == 2) { // Confirmed after 50 ms
        key1_pressed = 1;
      }
    } else { // Button released
      down_KEY1 = 0;
      LPC_PINCON->PINSEL4 &= ~BTN_KEY1_MASK;
      LPC_PINCON->PINSEL4 |= BTN_KEY1_01; // Restore P2.11 to EINT1 function
      LPC_SC->EXTINT = (1U << 1); // Clear any glitch flag before re-enabling
      NVIC_EnableIRQ(EINT1_IRQn);
    }
  }
  // Debounce KEY2 (P2.12)
  if (down_KEY2 != 0) {
    if ((LPC_GPIO2->FIOPIN & (1U << 12)) == 0) { // Still pressed (active-low)
      down_KEY2++;
      if (down_KEY2 == 2) { // Confirmed after 50 ms
        key2_pressed = 1;
      }
    } else { // Button released
      down_KEY2 = 0;
      LPC_PINCON->PINSEL4 &= ~BTN_KEY2_MASK; // Restore P2.12 to EINT2 function
      LPC_PINCON->PINSEL4 |= BTN_KEY2_01;    // Restore P2.12 to EINT2 function
      LPC_SC->EXTINT = (1U << 2); // Clear any glitch flag before re-enabling
      NVIC_EnableIRQ(EINT2_IRQn);
    }
  }
  // Only disable/reset RIT when no other button is actively debouncing
  if ((down_INT0 == 0) && (down_KEY1 == 0) && (down_KEY2 == 0)) {
    disable_rit();
    reset_rit();
  }

  LPC_RIT->RICTRL |= 0x1; /* clear interrupt flag */

  return;
}

