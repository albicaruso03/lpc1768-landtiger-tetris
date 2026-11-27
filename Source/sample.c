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
#include "timer.h"
#include "button.h"
#include "joystick\joystick.h"
#include "RIT\RIT.h"

int Game_Over_flag;
#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to
													//		find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif
//volatile int t;
int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
  LCD_Initialization();
	LCD_Clear(Black);
	Tetris_init();
	joystick_init();	
	
	LPC_TIM3->MR0 = 0xFFFFFFFF;
	LPC_TIM3->MCR = 2;
	LPC_TIM3->TCR = 1; //enable timer 3
	
	#ifdef SIMULATOR
	init_timer(0, 0x65B9A); 						// 1s = 0x17D7840 / 60 = 0x65B9A: 1 second in simulation
	init_timer(2, (LPC_TIM0->MR0) / 2);
	init_timer(1, 0x1388);
	#endif
	
	#ifndef SIMULATOR
	init_timer(0, 0x17D7840); 
	init_timer(2, (LPC_TIM0->MR0) / 2);
	init_timer(1, 0x3D090);
	#endif
	
	BUTTON_init();	//in this position to avoid bugs
	while(1) {}
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
