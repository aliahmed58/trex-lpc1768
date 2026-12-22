/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "lcd.h"
#include "touchpanel.h"
#include "button.h"
#include "game.h"
#include "rit/rit.h"
#include "systick.h"
#include "timer.h"
#include "util.h"
#include "sprite.h"
#include <stddef.h>

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	
  LCD_Initialization();
	LCD_Clear(BG_COLOR);
  TP_Init();
	// TouchPanel_Calibrate();
	
	// LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	// LPC_SC->PCON &= ~(0x2);						
	// SCB->SCR |= 0x2;											/* set SLEEPONEXIT */
  
  GameState game_state = {
    .game_time = game_time_s,
    .state = READY,
    .curr_joystick = NONE,
    .multiplier = 1,
    .running_speed = 1,
    .joystick_bonus_active = 0,
    .score = 99999,
  };

  TrexState trex_state = {
    .jumps = 0,
    .entity = {
      .old_x_pos = 0,
      .old_y_pos = (GROUND_Y - DINO_H),
      .x_pos = 0,
      .y_pos = (GROUND_Y - DINO_H),
      .rect = cat_idle1,
    }
  };
  Obstacle obstacles[] = {
    {0, 0, HIGH},
    {0, 0, LOW},
  };
  size_t obstacles_len = sizeof(obstacles) / sizeof(obstacles[0]);

  init_rit(0x004C4B40);
  enable_rit();

  // only enable INT0 after drawing initial frame at ready state to start game logic 
  draw_frame(&game_state, &trex_state, obstacles, obstacles_len);
  init_int0();
  init_timers();

  while (game_state.state == READY) {
    __asm ("wfi");
    if (int0_pressed == 1) {
      game_state.state = PLAYING;
      int0_pressed = 0;
    }
  }
  // systick timer for frames 16ms
  init_systick_timer(16);
  
  while (1) {
    if (!frame_pending) {
      __asm ("wfi");
    } 
    frame_pending = 0;

    draw_frame(&game_state, &trex_state, obstacles, obstacles_len);
    game_state.game_time = game_time_s;

    switch (game_state.state) {

      case READY:
        while (int0_pressed == 0) {
          __asm("wfi");
        }
        if (int0_pressed == 1) {
          game_state.state = PLAYING;
          enable_timer(LPC_TIM0);
          int0_pressed = 0;
          // enable interrupts on key1 and key2
          init_key1();
          init_key2();
        }
        break;

      case PAUSED:
        trex_state.entity.rect = cat_idle1;
        if (key1_pressed == 1) {
          game_state.state = PLAYING; 
          enable_timer(LPC_TIM0);
          key1_pressed = 0;
        }
        break;

      case PLAYING:
        if (key1_pressed == 1) {
          game_state.state = PAUSED;
          disable_timer(LPC_TIM0);
          key1_pressed = 0;
        }

        if (key2_pressed == 1) {
          trex_jump(&trex_state);
        }

        // animate trex
        trex_state.entity.rect = cat_anims[(trex_state.anim_ctr >> 3) & 3];
        trex_state.anim_ctr ++;

        trex_movement(&trex_state);

        // loss based on time
        if (game_state.game_time <= 0) {
          game_state.state = READY;
          disable_timer(LPC_TIM0);
        }

        break;

      default:
        break;
    }
  }

}
