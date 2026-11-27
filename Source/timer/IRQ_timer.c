/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "GLCD.h" 
#include <stdio.h> /*for sprintf*/

int tetromino_in = 0;
volatile uint16_t X_start; 
volatile uint16_t Y_start;
volatile int i;
volatile int right_limit = 0;
volatile int left_limit = 0;
volatile int pos_limit = 0;
int score = -10;
static int HighScore = 0;
int ClearLin = 0;
extern Game_Over_flag, pause;


void TIMER0_IRQHandler (void) {
score += Tetris_Score(tetromino_in);
uint16_t y = 0;
int z = 0;
uint16_t last_y;

	if(tetromino_in == 0){
		
		i =rand() % 7;
		
		for(y = 320-SIZE_SQUARE; y >= (320-SIZE_SQUARE*19); y -= SIZE_SQUARE){
			int k = z;
			z += Tetris_clear_line(Tetris_check_line(y), y);
			if(k != z){
				last_y = y;
				score += 100;
				ClearLin ++;
			}
		}
		if(z == 4)
			score += 200;	//TETRIS!
		//Tetris_clear_line(Tetris_check_line(320-SIZE_SQUARE*20-1), 320-SIZE_SQUARE*20);			//dava problemi il check della prima riga in alto
		Tetris_rolling(z,last_y);
	}
Tetris_PrintScore((SIZE_SQUARE*10+5), (320 - SIZE_SQUARE*15), score, White, Black);
Tetris_PrintScore((SIZE_SQUARE*10+5), (320 - SIZE_SQUARE*10), HighScore, White, Black);
Tetris_PrintScore((SIZE_SQUARE*10+5), (320 - SIZE_SQUARE*5), ClearLin, White, Black);
	
	switch(i){
		case 0:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				if(Tetris_O(X_start, Y_start, Yellow, 1) == 1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_O(X_start, Y_start, Yellow, 1);
				tetromino_in = 1;
			} else {
				Tetris_O(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320-SIZE_SQUARE) | Tetris_O(X_start, Y_start, Yellow, 1) == 1)
				{
					Tetris_O(X_start, Y_start - SIZE_SQUARE, Yellow, 1);
					tetromino_in = 0;
				} else {
						Tetris_O(X_start, Y_start, Yellow, 1);
				}
			}
			if(X_start < ((SIZE_SQUARE * 10) - 2*SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;

		case 1:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				if(Tetris_I(X_start, Y_start, Cyan	, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;

				}
				Tetris_I(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_I(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
				} else {
						Tetris_I(X_start, Y_start, Cyan, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 7:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				Tetris_I_L(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 3*SIZE_SQUARE) | Tetris_I_L(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I_L(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
				} else {
						Tetris_I_L(X_start, Y_start, Cyan, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0 ) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)&(X_start <= (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 2:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				if(Tetris_T(X_start, Y_start, Magenta, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_T(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 8:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_L(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_L(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_L(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_L(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 9:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_U(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_T_U(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_U(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_U(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 10:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_R(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_R(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_R(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_R(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;

		case 3:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				if(Tetris_J(X_start, Y_start, Blue, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_J(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 11:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_L(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_J_L(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_L(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_L(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 12:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_U(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_U(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_U(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_U(X_start, Y_start, Blue, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 13:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_R(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_R(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_R(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_R(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 4:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				if(Tetris_L(X_start, Y_start, Blue2, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start > 0) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 14:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 15:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_U(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_U(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_U(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_U(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 16:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_R(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_L_R(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_R(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_R(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
	
		case 5:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				if(Tetris_S(X_start, Y_start, Green, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_S(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 4*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 17:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_L(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Y_start == (289)/*<-- bug solution*/ | Tetris_S_L(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_L(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_L(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 18:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_U(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S_U(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_U(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_U(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 19:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_R(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_S_R(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_R(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_R(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(((X_start >= 0) & (X_start < 0xF000)) & ((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000))) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 6:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				if(Tetris_Z(X_start, Y_start, Red, 1)==1){
					Game_Over(&score, &HighScore, &ClearLin);
					Game_Over_flag = 1;
					goto	end_interrupt;
				}
				Tetris_Z(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_Z(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 20:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_L(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_L(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_L(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_L(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start >= SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 21:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_U(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_U(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_U(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_U(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 22:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_R(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_R(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_R(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_R(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start <= (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		}
		if (((LPC_RIT->RICTRL & (1<<3)) == 0)&(!pause)){
		init_RIT((LPC_TIM0->MR0) / 60000);
		enable_RIT();
	}
	end_interrupt:
		LPC_TIM0->IR = 1;			/* clear interrupt flag */
		return;
}

void TIMER1_IRQHandler (void) {
	disable_RIT();
	if(tetromino_in == 0)
		i = rand() % 7;
	
	switch(i){
		case 0:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_O(X_start, Y_start, Yellow, 1);
				tetromino_in = 1;
			} else {
				Tetris_O(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320-SIZE_SQUARE) | Tetris_O(X_start, Y_start, Yellow, 1) == 1)
				{
					Tetris_O(X_start, Y_start - SIZE_SQUARE, Yellow, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_O(X_start, Y_start, Yellow, 1);
				}
			}
			if(X_start < ((SIZE_SQUARE * 10) - 2*SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;

		case 1:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				Tetris_I(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_I(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_I(X_start, Y_start, Cyan, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 7:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				Tetris_I_L(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 3*SIZE_SQUARE) | Tetris_I_L(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I_L(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_I_L(X_start, Y_start, Cyan, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0 ) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)&(X_start <= (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
					
		case 2:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_T(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 8:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_L(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_L(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_L(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_T_L(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 9:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_U(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_T_U(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_U(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_T_U(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 10:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_R(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_R(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_R(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_T_R(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 3:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_J(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 11:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_L(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_J_L(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_L(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_J_L(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 12:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_U(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_U(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_U(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_J_U(X_start, Y_start, Blue, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 13:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_R(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_R(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_R(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_J_R(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 4:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start > 0) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 14:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_L_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 15:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_U(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_U(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_U(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_L_U(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 16:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_R(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_L_R(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_R(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_L_R(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
	
		case 5:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_S(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 4*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 17:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_L(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (290) | Y_start == (289) | Tetris_S_L(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_L(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_S_L(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 18:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_U(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S_U(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_U(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_S_U(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 19:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_R(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (290) | Tetris_S_R(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_R(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_S_R(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(((X_start >= 0) & (X_start < 0xF000)) & ((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000))) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 6:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_Z(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_Z(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 20:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_L(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_L(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_L(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_Z_L(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start >= SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 21:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_U(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_U(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_U(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_Z_U(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 22:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_R(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_R(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_R(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
					disable_timer(1);
					enable_timer(0);
				} else {
						Tetris_Z_R(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start <= (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		}
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

void TIMER2_IRQHandler (void) {
if(tetromino_in == 0)
		i = rand() % 7;
	
	switch(i){
		case 0:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_O(X_start, Y_start, Yellow, 1);
				tetromino_in = 1;
			} else {
				Tetris_O(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320-SIZE_SQUARE) | Tetris_O(X_start, Y_start, Yellow, 1) == 1)
				{
					Tetris_O(X_start, Y_start - SIZE_SQUARE, Yellow, 1);
					tetromino_in = 0;
				} else {
						Tetris_O(X_start, Y_start, Yellow, 1);
				}
			}
			if(X_start < ((SIZE_SQUARE * 10) - 2*SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;

		case 1:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				Tetris_I(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_I(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
				} else {
						Tetris_I(X_start, Y_start, Cyan, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 7:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*20;
				Tetris_I_L(X_start, Y_start, Cyan	, 1);
				tetromino_in = 1;
			} else {
				Tetris_I_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 3*SIZE_SQUARE) | Tetris_I_L(X_start, Y_start, Cyan, 1) == 1)
				{
					Tetris_I_L(X_start, Y_start - SIZE_SQUARE, Cyan, 1);
					tetromino_in = 0;
				} else {
						Tetris_I_L(X_start, Y_start, Cyan, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0 ) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)&(X_start <= (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 2:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 8:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_L(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_L(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_L(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_L(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 9:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_U(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_T_U(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_U(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_U(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		
		case 10:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_T_R(X_start, Y_start, Magenta, 1);
				tetromino_in = 1;
			} else {
				Tetris_T_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_T_R(X_start, Y_start, Magenta, 1) == 1)
				{
					Tetris_T_R(X_start, Y_start - SIZE_SQUARE, Magenta, 1);
					tetromino_in = 0;
				} else {
						Tetris_T_R(X_start, Y_start, Magenta, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start > 0)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;

		case 3:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 11:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_L(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_J_L(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_L(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_L(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 12:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_U(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_U(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_U(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_U(X_start, Y_start, Blue, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 13:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_J_R(X_start, Y_start, Blue, 1);
				tetromino_in = 1;
			} else {
				Tetris_J_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_J_R(X_start, Y_start, Blue, 1) == 1)
				{
					Tetris_J_R(X_start, Y_start - SIZE_SQUARE, Blue, 1);
					tetromino_in = 0;
				} else {
						Tetris_J_R(X_start, Y_start, Blue, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 4:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start > 0) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 14:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_L(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_L(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_L(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_L(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 15:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_U(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_L_U(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_U(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_U(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 16:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*18;
				Tetris_L_R(X_start, Y_start, Blue2, 1);
				tetromino_in = 1;
			} else {
				Tetris_L_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320) | Tetris_L_R(X_start, Y_start, Blue2, 1) == 1)
				{
					Tetris_L_R(X_start, Y_start - SIZE_SQUARE, Blue2, 1);
					tetromino_in = 0;
				} else {
						Tetris_L_R(X_start, Y_start, Blue2, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
	
		case 5:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 4*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 17:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_L(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Y_start == (289)/*<-- bug solution*/ | Tetris_S_L(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_L(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_L(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 18:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_U(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_S_U(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_U(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_U(X_start, Y_start, Green, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 3*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 19:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*6/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_S_R(X_start, Y_start, Green, 1);
				tetromino_in = 1;
			} else {
				Tetris_S_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_S_R(X_start, Y_start, Green, 1) == 1)
				{
					Tetris_S_R(X_start, Y_start - SIZE_SQUARE, Green, 1);
					tetromino_in = 0;
				} else {
						Tetris_S_R(X_start, Y_start, Green, 1);
				}
			}
			if((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000)) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if((X_start >= 0) & (X_start < 0xF000)) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(((X_start >= 0) & (X_start < 0xF000)) & ((X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) | (X_start > 0xF000))) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
			
		case 6:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - SIZE_SQUARE) | Tetris_Z(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 20:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_L(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_L(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_L(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_L(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_L(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > 0) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start >= SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
					
		case 21:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_U(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_U(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_U(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_U(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_U(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			break;
					
		case 22:
			if(tetromino_in == 0)
			{
				X_start = SIZE_SQUARE*8/2; 
				Y_start = 320 - SIZE_SQUARE*19;
				Tetris_Z_R(X_start, Y_start, Red, 1);
				tetromino_in = 1;
			} else {
				Tetris_Z_R(X_start, Y_start, Black, 0);
				Y_start = Y_start + SIZE_SQUARE;
				if (Y_start == (320 - 2*SIZE_SQUARE) | Tetris_Z_R(X_start, Y_start, Red, 1) == 1)
				{
					Tetris_Z_R(X_start, Y_start - SIZE_SQUARE, Red, 1);
					tetromino_in = 0;
				} else {
						Tetris_Z_R(X_start, Y_start, Red, 1);
				}
			}
			if(X_start < (SIZE_SQUARE * 10) - SIZE_SQUARE) {
				right_limit = 1;
			}	else {
					right_limit = 0; }
			if(X_start > SIZE_SQUARE) {
				left_limit = 1;
			}	else {
					left_limit = 0; }
			if(X_start <= (SIZE_SQUARE * 10) - 2*SIZE_SQUARE) {
				pos_limit = 1;
			}	else {
					pos_limit = 0; }
			break;
		}
	
  LPC_TIM2->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
**                            End Of File
******************************************************************************/
