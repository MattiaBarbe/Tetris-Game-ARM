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
#include "../led/led.h"
#include "../joystick/joystick.h"
#include "../RIT/RIT.h"
#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif
extern int updateMatrice;
int matrice[20][10]={0};
extern int generateNewBlock;
extern int down;
extern int hardFall;
int gameState=3;




void drawBlock(int x, int y,int number){
	uint16_t color;
	if(number==0){
	 color=Black;
	}
	else if(number==1){
		 color=Cyan;
	}
	else if(number==3){
		 color=Yellow;
	}
	else if(number==4){
		 color=Magenta;
	}
	else if(number==5){
		 color=Blue;
	}
	else if(number==6){
		 color=Orange;
	}
	else if(number==7){
		 color=Green;
	}
	else if(number==8){
		 color=Red;
	}
	int i;
	int j;
	x=x*14;
	y=y*14;
	for(i=0;i<14;i++){
		for(j=0;j<14;j++){
			LCD_SetPoint(x+i,y+j,color);
		}
	}
}
/*
0 void
2 blocked
1 i
o	3
t	4
j 5
l 6
s 7
z 8
*/

int newMatrix(int matrice[20][10], int random){
		
		if(random==0){
			if(matrice[0][0]==0 && matrice[0][1]==0 && matrice[0][2]==0 && matrice[0][3]==0){
				matrice[0][0]=1;
				matrice[0][1]=1;
				matrice[0][2]=1;
				matrice[0][3]=1;
				//i -->1
				drawBlock(0,0,1);
				drawBlock(1,0,1);
				drawBlock(2,0,1);
				drawBlock(3,0,1);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else if(random==1){
			if(matrice[0][0]==0 && matrice[0][1]==0 && matrice[1][0]==0 && matrice[1][1]==0){
				matrice[0][0]=3;
				matrice[0][1]=3;
				matrice[1][0]=3;
				matrice[1][1]=3;
				//o
				drawBlock(0,0,3);
				drawBlock(1,0,3);
				drawBlock(0,1,3);
				drawBlock(1,1,3);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else if(random==2){
			if(matrice[0][0]==0 && matrice[0][1]==0 && matrice[0][2]==0 && matrice[1][1]==0){
				matrice[0][0]=4;
				matrice[0][1]=4;
				matrice[0][2]=4;
				matrice[1][1]=4;
				//T
				drawBlock(0,0,4);
				drawBlock(1,0,4);
				drawBlock(2,0,4);
				drawBlock(1,1,4);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else if(random==3){
			if(matrice[0][1]==0 && matrice[1][1]==0 && matrice[2][1]==0 && matrice[2][0]==0){
				matrice[0][1]=5;
				matrice[1][1]=5;
				matrice[2][1]=5;
				matrice[2][0]=5;
				//j
				drawBlock(1,0,5);
				drawBlock(1,1,5);
				drawBlock(1,2,5);
				drawBlock(0,2,5);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else if(random==4){
			if(matrice[0][0]==0 && matrice[1][0]==0 && matrice[2][0]==0 && matrice[2][1]==0){
				matrice[0][0]=6;
				matrice[1][0]=6;
				matrice[2][0]=6;
				matrice[2][1]=6;
				//L
				drawBlock(0,0,6);
				drawBlock(0,1,6);
				drawBlock(0,2,6);
				drawBlock(1,2,6);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else if(random==5){
			if(matrice[0][1]==0 && matrice[0][2]==0 && matrice[1][0]==0 && matrice[1][1]==0){
				matrice[0][1]=7;
				matrice[0][2]=7;
				matrice[1][0]=7;
				matrice[1][1]=7;
				//s
				drawBlock(1,0,7);
				drawBlock(2,0,7);
				drawBlock(0,1,7);
				drawBlock(1,1,7);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
		else{
			if(matrice[0][0]==0 && matrice[0][1]==0 && matrice[1][1]==0 && matrice[1][2]==0){
				matrice[0][0]=8;
				matrice[0][1]=8;
				matrice[1][1]=8;
				matrice[1][2]=8;
				//Z
				drawBlock(0,0,8);
				drawBlock(1,0,8);
				drawBlock(1,1,8);
				drawBlock(2,1,8);
				return 1;
			}
			else{
				gameState=2;
				return 0;
			}
		}
}

void drawMatrix(){
		int i;
		int j;
		for(i=0;i<20;i++){
			for(j=0;j<10;j++){
				if(matrice[i][j]!=0 && matrice[i][j]<10){
						drawBlock(j,i,matrice[i][j]);
				}
				else if(matrice[i][j]>10){
						drawBlock(j,i,matrice[i][j]-10);
				}
				else{
						drawBlock(j,i,0);
				}
			}
		}
		generateNewBlock=0;
}



int collision(int matrice[20][10],int move){
	//1--> means can go on
	if(move==0){ //down control
		int y;
		int x;
		for(x=19;x>=0;x--){
			for(y=9;y>=0;y--){
					if(matrice[x][y]!=0 && matrice[x][y]<10 ){
						if(x!=19){
						 if(matrice[x+1][y]>10){
							return 0;
						}
					}
					else{
						return 0;
					}
				}	
			}
		}
		return 1;
	}
	else if(move==1){ //right control
		int y;
		int x;
		for(x=19;x>=0;x--){
			for(y=9;y>=0;y--){
					if(matrice[x][y]!=0 && matrice[x][y]<10){
						if(y!=9){
						 if(matrice[x][y+1]>10){
							return 0;
						}
					}
					else{
						return 0;
					}
				}	
			}
		}
		return 1;
	}
	else if(move==2){ //left control
		int y;
		int x;
		for(x=19;x>=0;x--){
			for(y=0;y<10;y++){
					if(matrice[x][y]!=0 && matrice[x][y]<10){
						if(y!=0){
						 if(matrice[x][y-1]>10){
							return 0;
						}
					}
					else{
						return 0;
					}
				}	
			}
		}
		return 1;
	}
	else{
		return 0;
	}
}

int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	BUTTON_init();												/* BUTTON Initialization              */
	joystick_init();											/* Joystick Initialization            */
	
  LCD_Initialization();
	LCD_Clear(Black);
	
	//screen 240x320
	//10x20 blocks
	//game 140x320
	//score 100x320
	//block dimension 14
	
	/*LCD_DrawLine(0, 0, 0,MAX_Y , White); //left line
	LCD_DrawLine(140, 0, 140,MAX_Y , White); //middle line
	LCD_DrawLine(0, 0, 140,0 , White); //top line
	LCD_DrawLine(0, MAX_Y, 140,MAX_Y , White); //bottom line*/
	
	GUI_Text(200, 0, (uint8_t *) "ciao", White, Blue);
	/*int matrice[10][21]={0};
	int i;
	for(i=0;i<10;i++){
		matrice[i][20]=2;
	}*/						/* 50ms * 25MHz = 1.25*10^6 = 0x1312D0 */
	//init_timer(0, 0x61A8 ); 						  /* 1ms * 25MHz = 25*10^3 = 0x6108 */
	//init_timer(0, 0x9D090 ); 						    /* 500us * 25MHz = 1.25*10^3 = 0x4E2 */
	//init_timer(0, 0xC8 );
	/* 8us * 25MHz = 200 ~= 0xC8 */
	init_timer(0, 0x6D090 ); 
	init_RIT(0xf4240);										//freq 
	int joystickDown=0;
	
	while(1){
		if(updateMatrice==1){ //UPDATE MATRIX
			updateMatrice=0;
			generateNewBlock=3;
			drawMatrix();
		}
		//********
		if(hardFall==1){// HARD DROP
			int i;
			int j;
			while(collision(matrice,0)==1){
					for(i=18;i>=0;i--){
						for(j=0;j<10;j++){
							if(matrice[i][j]<10 && matrice[i][j]!=0){
								matrice[i+1][j]=matrice[i][j];
								matrice[i][j]=0;
							}
						}
					}	
			}
			for(i=0;i<20;i++){
				for(j=0;j<10;j++){
					if(matrice[i][j]<10 && matrice[i][j]!=0){
						matrice[i][j]=matrice[i][j]+10;
					}
				}
			}
			hardFall=0;
			updateMatrice=1;
		}
		//***************
		
	}
	
	
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);						
	SCB->SCR |= 0x2;											/* set SLEEPONEXIT */
	
	__ASM("wfi");

}


/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
