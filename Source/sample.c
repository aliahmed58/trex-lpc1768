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
#include "GLCD.h" 
#include "TouchPanel.h"
#include "button.h"
#include "game.h"
#include "rit/rit.h"
#include "systick.h"
#include "timer.h"
#include "util.h"
#include <stddef.h>

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	
  LCD_Initialization();

  TP_Init();
	// TouchPanel_Calibrate();
	
	// LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	// LPC_SC->PCON &= ~(0x2);						
	// SCB->SCR |= 0x2;											/* set SLEEPONEXIT */
  
  GameState game_state = {
    .game_time = 10,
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
      .old_y_pos = (MAX_Y - 20) * (DINO_H),
      .x_pos = 0,
      .y_pos = (MAX_Y - 20) * (DINO_H),
      .rect = trex_idle,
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

  // enable timer 0 for game time countdown
  enable_timer(LPC_TIM0);
  // systick timer for frames 16ms
  init_systick_timer(16);
  // enable interrupts on key1 and key2
  init_key1();
  init_key2();
  
  while (1) {
    if (!frame_pending) {
      __asm ("wfi");
    } 
    frame_pending = 0;
    // update game time at every cycle that the handler updates
    game_state.game_time = game_time_s;

    // drawing stuff
    draw_frame(&game_state, &trex_state, obstacles, obstacles_len);
    //draw_obstacles(obstacles, obstacles_len);

    // check for key presses: key1, key2
    if (key1_pressed == 1) {
      // flips game state (PAUSED, PLAYING)
      game_state.state = !game_state.state;
      if (game_state.state == PLAYING) {
        enable_timer(LPC_TIM0);
      }
      // ack
      key1_pressed = 0;
    }

    // if game in PAUSED state, disable timer0, skip after drawing
    if (game_state.state == PAUSED) {
      // make trex idle
      trex_state.entity.rect = trex_idle;
      disable_timer(LPC_TIM0);
      continue; 
    }

    // otherwise animate trex
    trex_state.entity.rect = trex_anims[trex_state.anim_ctr & 1];
    trex_state.anim_ctr += 1;

    if (key2_pressed == 1) {
      key2_pressed = 0;
    }
    
    // player movement updates in 
  }

}
