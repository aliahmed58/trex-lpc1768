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
#include "game/game.h"
#include "systick.h"
#include "timer.h"
#include "util.h"
#include <stddef.h>


#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

extern volatile uint8_t frame_pending;

int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	
  LCD_Initialization();
	
  TP_Init();
	TouchPanel_Calibrate();
	
	LCD_Clear(Black);
	GUI_Text(0, 280, (uint8_t *) " touch here : 1 sec to clear  ", Red, White);
	//LCD_DrawLine(0, 0, 200, 200, White);
	//init_timer(0, 0x1312D0 ); 						/* 50ms * 25MHz = 1.25*10^6 = 0x1312D0 */
	//init_timer(0, 0x6108 ); 						  /* 1ms * 25MHz = 25*10^3 = 0x6108 */
	//init_timer(0, 0x4E2 ); 						    /* 500us * 25MHz = 1.25*10^3 = 0x4E2 */
	//init_timer(0, 0xC8 ); 						    /* 8us * 25MHz = 200 ~= 0xC8 */
  
  // 1s timer to count game time
  TimerSt timer0 = {
    .timer = LPC_TIM0,
    .mr0   = 100,
    .mr1   = 100,
    .mcr   = 0x3,
    .pclk  = 0,
  };
  init_timer(&timer0);
	
	// LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	// LPC_SC->PCON &= ~(0x2);						
	// SCB->SCR |= 0x2;											/* set SLEEPONEXIT */
  
  GameState game_state = {
    .game_time = 0,
    .state = READY,
    .curr_joystick = NONE,
    .multiplier = 1,
    .running_speed = 1,
    .joystick_bonus_active = 0,
    .score = 0,
  };

  TrexState trex_state = {
    .x_pos = 0,
    .y_pos = 0,
    .jumps = 0,
  };

  Obstacle obstacles[] = {
    {0, 0, HIGH},
    {0, 0, LOW},
  };

  size_t obstacles_len = sizeof(obstacles) / sizeof(obstacles[0]);

  while (1) {
    if (!frame_pending) {
      __asm ("wfi");
    } 
    frame_pending = 0;
    // update game time at every cycle that the handler updates
    game_state.game_time = game_time_s;

    // drawing stuff
    draw_background();
    draw_player(&trex_state);
    draw_obstacles(obstacles, obstacles_len);

    // check for key presses: int0, key1, key2
    if (int0_pressed == 1) {
      // ignore if it's paused
      if (game_state.state != PAUSED) {
        game_state.state = PLAYING;
      }
      // ack
      int0_pressed = 0;
    }
    if (key1_pressed == 1) {
      if (game_state.state != READY) {
        if (game_state.state == PLAYING) game_state.state = PAUSED;
        else if (game_state.state == PAUSED) game_state.state = PLAYING;
      }
      // ack
      key1_pressed = 0;
    }

    // if game in ready state, skip after drawing
    if (game_state.state == READY || game_state.state == PAUSED) {
      continue;
    }

    if (key2_pressed == 1) {
      key2_pressed = 0;
    }
    
    // player movement updates in 
  }

}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
