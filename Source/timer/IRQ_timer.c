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
#include "TouchPanel.h"
#include <stdio.h> /*for sprintf*/
#include <stdlib.h>



/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
extern int matrice[20][10];
extern void drawBlock(int x,int y,int number);
//extern void drawMatrix(int matrice[20][10]);
extern int newMatrix(int matrice[20][10],int random);
extern int collision(int matrice[20][10],int move);

int i;
int generateNewBlock=0; //0 --> Yes
int moveOn;
int stop=0;
int updateMatrice=0;


//matrice[0][0]=1;
//block =0 --> void
//block =1 --> can traslate
//bloack=2 --> block can't move


void TIMER0_IRQHandler (void)
{
	
	if(generateNewBlock==0){
		int num=(rand()%7);
		stop=newMatrix(matrice,num);
	}
	moveOn=collision(matrice,0);
	if (stop!=0){
		if(moveOn==1){
			generateNewBlock=1;
			int x;
			int y;
			for(x=19;x>=0;x--){
				for(y=9;y>=0;y--){
						if(matrice[x][y]!=0 && matrice[x][y]<10){
								matrice[x+1][y]=matrice[x][y];
								matrice[x][y]=0;
								drawBlock(y,x+1,matrice[x+1][y]);
								drawBlock(y,x,0);
						}
				}
			}
		}
		else{
			generateNewBlock=0;
			int x;
			int y;
			for(x=19;x>=0;x--){
				for(y=9;y>=0;y--){
						if(matrice[x][y]!=0 && matrice[x][y]<10){
								matrice[x][y]=matrice[x][y]+10;
						}
				}
			}	
		}
		
		int x;
		int y;
		for(x=19;x>=0;x--){
			int count=0;
				for(y=9;y>=0;y--){
					if(matrice[x][y]>10){
						count++;
					}
				}
				if(count==10){
					int x1;
					int y1;
					for(x1=x;x1>=0;x1--){
						for(y1=0;y1<=9;y1++){
							if(x1!=0){
								matrice[x1][y1]=matrice[x1-1][y1];
							}
							else{
								matrice[0][y1]=0;
							}
						}
					}
					updateMatrice=1;
					x++;
				}
			}
		}
	
//resettare linea se piena
  LPC_TIM0->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
