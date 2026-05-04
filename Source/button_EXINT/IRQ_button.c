#include "button.h"
#include "LPC17xx.h"
#include "GLCD.h"
#include "../led/led.h"

extern int gameState;
extern int updateMatrice;
extern unsigned char lfsr_step(unsigned char current_state, unsigned char taps, int *output_bit);
int hardFall=0;
extern int matrice[20][10];
void EINT0_IRQHandler (void)	
  
{
	
  LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  
{
	if(gameState==0){ //stop pause
		enable_timer(0);
		enable_RIT();
		gameState=1;
	}
	else if(gameState==1){ //pause
		disable_timer(0);
		disable_RIT();
		gameState=0;
	}
	else if(gameState==2){ //game lost
		disable_timer(0);
		disable_RIT();
		gameState=3;
		int i;
		int j;
		for(i=0;i<20;i++){
			for(j=0;j<10;j++){
				matrice[i][j]=0;
			}
		}
		updateMatrice=1;
	}
	else if(gameState==3){ //game start
		enable_RIT();
		enable_timer(0);
		
		gameState=1;
	}
  
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */

}

void EINT2_IRQHandler (void)	  
{
	hardFall=1;
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}


