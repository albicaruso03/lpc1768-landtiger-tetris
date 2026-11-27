#include "button.h"
#include "LPC17xx.h"
#include "GLCD.h" 
#include "stdlib.h"

extern Game_Over_flag;
void EINT0_IRQHandler (void)	  
{
  LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}

int pause = 0;
void EINT1_IRQHandler (void)	  
{
	static int t1 = 0;
	static int t;
	
	t = LPC_TIM3->TC;
	if((abs(t - t1)) > 200000){
		t1 = t;
		if(Game_Over_flag == 1){
			Game_Over_flag = 0;
			LCD_Clear(Black);
			Tetris_init();
		}
		if(LPC_TIM1->TCR == 1)	{
			disable_timer(1);
			disable_RIT();
			GUI_Text((SIZE_SQUARE*12-3), 320-SIZE_SQUARE*2, (uint8_t*) "PAUSE",Red, White);
			pause = 1;
		} else if(LPC_TIM0->TCR != 1){
		enable_timer(0);
		init_RIT((LPC_TIM0->MR0) / 60000);
		enable_RIT();
		GUI_Text((SIZE_SQUARE*12-3), 320-SIZE_SQUARE*2, (uint8_t*) "     ",Black, Black);
		pause = 0;
		} else {
			disable_timer(0);
			disable_RIT();
			GUI_Text((SIZE_SQUARE*12-3), 320-SIZE_SQUARE*2, (uint8_t*) "PAUSE",Red, White);
			pause = 1;
		}
	}
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  
{
	//extern t;
	//static int t1 = 0;
	//if((t-t1) > 200000){
	//	t1 = t;
		disable_timer(0);
		enable_timer(1);
	//}
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}


