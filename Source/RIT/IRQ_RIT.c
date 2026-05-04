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
#include "../led/led.h"
#include "GLCD.h" 
#include "timer.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
extern int matrice[20][10];
extern int collision(int matrice[20][10],int move);
extern int joystickDown;
volatile int down=0;
extern int matrice[20][10];

void RIT_IRQHandler (void)
{					
	static int up=0;
	static int position=0;	
	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	//up
		int x;
		int y;
		int first=0;
		int startX=0;//coordinates 
		int startY=0;
		int diffX=0;
		int diffY=0;
		for(x=0;x<20;x++){
			for(y=0;y<10;y++){
				if(matrice[x][y]<10 && matrice[x][y]!=0 && first==0){
					first=1;
					if(y>6 && x<16){//out of range y column 
						diffY=10-y-4;
						diffX=0;
						startX=x+diffX;
						startY=y+diffY;
						
					}
					else if(y<6 && x>16){ //out of range x row
						diffY=0;
						diffX=20-x-4;
						startX=x+diffX;
						startY=y+diffY;
					}
					else if(y>6 && x>16){ //out of range x,y
						diffY=10-y-4;
						diffX=20-x-4;
						startX=x+diffX;
						startY=y+diffY;
						
					}
					else{//ok
						startX=x;
						startY=y;
					}
					
				}
			}
		}
		int temp[4][4]={0};
		int i=0;
		int j=0;
		for(x=startX;x<startX+4;x++){
			for(y=startY;y<startY+4;y++){
				if (matrice[x][y]<10){
					temp[i][j]=matrice[x][y];
				}
				else{
					temp[i][j]=0;
				}
				j++;
			}
			//i++; non serve incrementarlo ma non sappiamo perchè bug ?
		}
		//rotate matrix
		int ruotata[4][4];
		for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            ruotata[j][3 - i] = temp[i][j];
        }
    }
		i=0;
		j=0;
		int can=1;
		for(x=startX;x<startX+4;x++){
			for(y=startY;y<startY+4;y++){
				if(matrice[x][y]>10 && ruotata[i][j]!=0){
					can=0;
				}
				j++;
			}
			//i++;  //non serve incrementarlo ma non sappiamo perchè bug ?
		}
		i=0;
		j=0;
		if(can==1){
			for(x=startX;x<startX+4;x++){
				for(y=startY;y<startY+4;y++){
					matrice[x][y]=ruotata[i][j];
					drawBlock(y,x,ruotata[i][j]);
					j++;
				}
							//i++;  non serve incrementarlo ma non sappiamo perchè bug ?
			}
		}
		
		
	}
	else if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){ //right	
		int moveright=collision(matrice,1);
		if(moveright==1){
			int x;
			int y;
			for(x=19;x>=0;x--){
				for(y=9;y>=0;y--){
						if(matrice[x][y]!=0 && matrice[x][y]<10 ){
								matrice[x][y+1]=matrice[x][y];
								matrice[x][y]=0;
								drawBlock(y+1,x,matrice[x][y+1]);
								drawBlock(y,x,Black);
						}
				}
			}
		}
	}
	else if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	// left
		int moveleft=collision(matrice,2);
		if(moveleft==1){
			int x;
			int y;
			for(x=19;x>=0;x--){
				for(y=0;y<10;y++){
						if(matrice[x][y]!=0 && matrice[x][y]<10){
								matrice[x][y-1]=matrice[x][y];
								matrice[x][y]=0;
								drawBlock(y-1,x,matrice[x][y-1]);
								drawBlock(y,x,Black);
						}
				}
			}
		}
	}
	else{	//down
		if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){
			LPC_TIM0->MR0=0x61A8;
			LPC_TIM0->TC=0;
		}
		else{
			LPC_TIM0->MR0=0x6D090;
		}
		
	}
	
	
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
