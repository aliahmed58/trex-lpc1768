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
#include "lcd.h"
#include "timer.h"
#include "touchpanel.h"
#include "button.h"
#include "game.h"
#include "rit/rit.h"
#include "systick.h"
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
    .score = 0,
  };

  TrexState trex_state = {
    .jumps = 0,
    .entity = {
      .old_x_pos = 0,
      .old_y_pos = (GROUND_Y - CAT_H),
      .x_pos = 0,
      .y_pos = (GROUND_Y - CAT_H),
      .rect = cat_idle1,
    }
  };
  // init empty obstacles
  Obstacle obstacles[2];
  size_t obstacles_len = sizeof(obstacles) / sizeof(obstacles[0]);
  init_obstacles(obstacles, obstacles_len);

  init_rit(0x004C4B40);
  enable_rit();
  // init and enable systick timer for frames 16ms
  init_systick_timer(16);
  // init and enable buttons
  init_int0();
  init_key1();
  init_key2();

  // only init all timers
  init_timers();
  // draw line we only need this once
  draw_ground();

  while (1) {
    if (!frame_pending) {
      __asm ("wfi");
    } 
    frame_pending = 0;

    draw_frame(&game_state, &trex_state, obstacles, obstacles_len);

    switch (game_state.state) {
      case READY: {
        // start game
        if (int0_pressed == 1) {
          game_play(&game_state);
          clear_ui();
        } 
        break;
      }

      case PLAYING: {
        game_update(&game_state, &trex_state, obstacles, obstacles_len);

        if (key1_pressed == 1) {
          game_pause(&game_state);
          break;
        }

        if (key2_pressed == 1) {
          trex_jump(&trex_state); 
          key2_pressed = 0;
        }

        break;
      }

      case PAUSED: {
        if (key1_pressed == 1) {
          game_play(&game_state);
        }
        break;
      }
      
      case LOST: {
        if (timer1_done()) {
          LCD_ClearRect(GAME_OVER_BOX_X, GAME_OVER_BOX_Y, GAME_OVER_BOX_W, GAME_OVER_BOX_H);
          game_state.state = READY; 
        }
      }
      default:
        break;
    }

  }
}
