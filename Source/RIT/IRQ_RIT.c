/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "timer.h"
#include "GLCD.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

extern X_start, Y_start, i, right_limit, left_limit, pos_limit;
void RIT_IRQHandler (void)
{					
	static int up = 0;
	static int right = 0;
	static int left = 0;
	static int down = 0;
	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	
		/* Joytick UP pressed */
		up++;
		switch(up){
			case 1:
				switch (i){
					case 1:
						//if(pos_limit){
							disable_timer(0);
							i = 7;
							Tetris_I(X_start, Y_start, Black, 0);
							enable_timer(0);
						//}
						break;
					case 7:
						if(pos_limit){
							disable_timer(0);
							i = 1;
							Tetris_I_L(X_start, Y_start, Black, 0);
							enable_timer(0);
						}
						break;
						
						case 2:
						//if(pos_limit){
							disable_timer(0);
							i = 8;
							Tetris_T(X_start, Y_start, Black, 0);
							enable_timer(0);
						//}
						break;
					case 8:
						if(pos_limit){
							disable_timer(0);
							i = 9;
							Tetris_T_L(X_start, Y_start, Black, 0);
							enable_timer(0);
						}
						break;
						
						case 9:
					//	if(pos_limit){
							disable_timer(0);
							i = 10;
							Tetris_T_U(X_start, Y_start, Black, 0);
							enable_timer(0);
						//}
						break;
						
						case 10:
							if(pos_limit){
								disable_timer(0);
								i = 2;
								Tetris_T_R(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 3:
							if(pos_limit){
								disable_timer(0);
								i = 11;
								Tetris_J(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 11:
						//	if(pos_limit){
								disable_timer(0);
								i = 12;
								Tetris_J_L(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
							
						case 12:
							if(pos_limit){
								disable_timer(0);
								i = 13;
								Tetris_J_U(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 13:
							//if(pos_limit){
								disable_timer(0);
								i = 3;
								Tetris_J_R(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
						
						case 4:
							if(pos_limit){
								disable_timer(0);
								i = 14;
								Tetris_L(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
						
						case 14:
							//if(pos_limit){
								disable_timer(0);
								i = 15;
								Tetris_L_L(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
						
						case 15:
							if(pos_limit){
								disable_timer(0);
								i = 16;
								Tetris_L_U(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 16:
						//	if(pos_limit){
								disable_timer(0);
								i = 4;
								Tetris_L_R(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
						
						case 5:
							//if(pos_limit){
								disable_timer(0);
								i = 17;
								Tetris_S(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
						
						case 17:
							if(pos_limit){
								disable_timer(0);
								i = 18;
								Tetris_S_L(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
						
						case 18:
							//if(pos_limit){
								disable_timer(0);
								i = 19;
								Tetris_S_U(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
						
						case 19:
							if(pos_limit){
								disable_timer(0);
								i = 5;
								Tetris_S_R(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 6:
							//if(pos_limit){
								disable_timer(0);
								i = 20;
								Tetris_Z(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
							
						case 20:
							if(pos_limit){
								disable_timer(0);
								i = 21;
								Tetris_Z_L(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
							
						case 21:
							//if(pos_limit){
								disable_timer(0);
								i = 22;
								Tetris_Z_U(X_start, Y_start, Black, 0);
								enable_timer(0);
						//	}
						break;
							
						case 22:
							if(pos_limit){
								disable_timer(0);
								i = 6;
								Tetris_Z_R(X_start, Y_start, Black, 0);
								enable_timer(0);
							}
						break;
				}
				
				break;
			default:
				break;
		}
	}
	else{
			up=0;
	}
	
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	
		/* Joytick RIGHT pressed */
		right++;
			switch(right){
				case 1:
					switch(i){
						case 0:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_O(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_O(X_start, Y_start, Yellow, 1);
								enable_timer(0);
							}
							break;
						case 1:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_I(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_I(X_start, Y_start, Cyan, 1);
								enable_timer(0);
							}
							break;
						case 7:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_I_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_I_L(X_start, Y_start, Cyan, 1);
								enable_timer(0);
							}
							break;
						case 2:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_T(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_T(X_start, Y_start, Magenta, 1);
								enable_timer(0);
							}
							break;
						case 8:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_T_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_T_L(X_start, Y_start, Magenta, 1);
								enable_timer(0);
							}
							break;
						case 9:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_T_U(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_T_U(X_start, Y_start, Magenta, 1);
								enable_timer(0);
							}
							break;
						case 10:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_T_R(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_T_R(X_start, Y_start, Magenta, 1);
								enable_timer(0);
							}
							break;
						case 3:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_J(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_J(X_start, Y_start, Blue, 1);
								enable_timer(0);
							}
							break;
						case 11:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_J_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_J_L(X_start, Y_start, Blue, 1);
								enable_timer(0);
							}
							break;
						case 12:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_J_U(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_J_U(X_start, Y_start, Blue, 1);
								enable_timer(0);
							}
							break;
						case 13:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_J_R(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_J_R(X_start, Y_start, Blue, 1);
								enable_timer(0);
							}
							break;
						case 4:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_L(X_start, Y_start, Blue2, 1);
								enable_timer(0);								}
							break;
						case 14:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_L_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_L_L(X_start, Y_start, Blue2, 1);
								enable_timer(0);								}
							break;
						case 15:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_L_U(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_L_U(X_start, Y_start, Blue2, 1);
								enable_timer(0);								}
							break;
						case 16:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_L_R(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_L_R(X_start, Y_start, Blue2, 1);
								enable_timer(0);								}
							break;
						case 5:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_S(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_S(X_start, Y_start, Green, 1);
								enable_timer(0);
							}
							break;
						case 17:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_S_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_S_L(X_start, Y_start, Green, 1);
								enable_timer(0);
							}
							break;
						case 18:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_S_U(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_S_U(X_start, Y_start, Green, 1);
								enable_timer(0);
							}
							break;
						case 19:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_S_R(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_S_R(X_start, Y_start, Green, 1);
								enable_timer(0);
							}
							break;
						case 6:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_Z(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_Z(X_start, Y_start, Red, 1);
								enable_timer(0);
							}
							break;
						case 20:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_Z_L(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_Z_L(X_start, Y_start, Red, 1);
								enable_timer(0);
							}
							break;
						case 21:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_Z_U(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_Z_U(X_start, Y_start, Red, 1);
								enable_timer(0);
							}
							break;
						case 22:
							if(right_limit){
								disable_timer(0);
								X_start = X_start + SIZE_SQUARE;
								Tetris_Z_R(X_start - SIZE_SQUARE, Y_start, Black, 0);
								Tetris_Z_R(X_start, Y_start, Red, 1);
								enable_timer(0);
							}
							break;
					};
					break;
					default:
					break;
				}
			}
		else{
				right=0;
		}
	
	
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	
		/* Joytick LEFT pressed */
		left++;
		switch(left){
			case 1:
			switch(i){
				case 0:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_O(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_O(X_start, Y_start, Yellow, 1);
						enable_timer(0);
					}
					break;
				case 1:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_I(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_I(X_start, Y_start, Cyan, 1);
						enable_timer(0);
					}
					break;
				case 7:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_I_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_I_L(X_start, Y_start, Cyan, 1);
						enable_timer(0);
					}
					break;
				case 2:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_T(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_T(X_start, Y_start, Magenta, 1);
						enable_timer(0);
					}
					break;
				case 8:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_T_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_T_L(X_start, Y_start, Magenta, 1);
						enable_timer(0);
					}
					break;
				case 9:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_T_U(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_T_U(X_start, Y_start, Magenta, 1);
						enable_timer(0);
					}
					break;
				case 10:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_T_R(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_T_R(X_start, Y_start, Magenta, 1);
						enable_timer(0);
					}
					break;
				case 3:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_J(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_J(X_start, Y_start, Blue, 1);
						enable_timer(0);
					}
					break;
				case 11:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_J_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_J_L(X_start, Y_start, Blue, 1);
						enable_timer(0);
					}
					break;
				case 12:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_J_U(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_J_U(X_start, Y_start, Blue, 1);
						enable_timer(0);
					}
					break;
				case 13:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_J_R(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_J_R(X_start, Y_start, Blue, 1);
						enable_timer(0);
					}
					break;
				case 4:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_L(X_start, Y_start, Blue2, 1);
						enable_timer(0);								}
					break;
				case 14:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_L_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_L_L(X_start, Y_start, Blue2, 1);
						enable_timer(0);								}
					break;
				case 15:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_L_U(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_L_U(X_start, Y_start, Blue2, 1);
						enable_timer(0);								}
					break;
				case 16:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_L_R(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_L_R(X_start, Y_start, Blue2, 1);
						enable_timer(0);								}
					break;
				case 5:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_S(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_S(X_start, Y_start, Green, 1);
						enable_timer(0);
					}
					break;
				case 17:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_S_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_S_L(X_start, Y_start, Green, 1);
						enable_timer(0);
					}
					break;
				case 18:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_S_U(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_S_U(X_start, Y_start, Green, 1);
						enable_timer(0);
					}
					break;
				case 19:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_S_R(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_S_R(X_start, Y_start, Green, 1);
						enable_timer(0);
					}
					break;
				case 6:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_Z(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_Z(X_start, Y_start, Red, 1);
						enable_timer(0);
					}
					break;
				case 20:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_Z_L(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_Z_L(X_start, Y_start, Red, 1);
						enable_timer(0);
					}
					break;
				case 21:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_Z_U(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_Z_U(X_start, Y_start, Red, 1);
						enable_timer(0);
					}
					break;
				case 22:
					if(left_limit){
						disable_timer(0);
						X_start = X_start - SIZE_SQUARE;
						Tetris_Z_R(X_start + SIZE_SQUARE, Y_start, Black, 0);
						Tetris_Z_R(X_start, Y_start, Red, 1);
						enable_timer(0);
					}
					break;
					
			};
				break;
				default:
				break;
		}
	}
	else{
			left=0;
	}
	
	extern Game_Over_flag, pause;
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	
		/* Joytick DOWN pressed */
		down++;
		switch(down){
			case 1:
				disable_timer(0);
				enable_timer(2);
				break;
			default:
				break;
		}
	}
	else{
			down=0;
			disable_timer(2);
		if((LPC_TIM0->TCR != 1) & (LPC_TIM1->TCR != 1) & (Game_Over_flag != 1) & (pause != 1))
			enable_timer(0);
	}
	
	return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
