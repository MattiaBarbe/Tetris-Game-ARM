#include "LPC17xx.h"
#include "GLCD.h" 
#include "timer.h"
#include "button.h"
#include "../led/led.h"
#include "../joystick/joystick.h"
#include "../RIT/RIT.h"

void blocco(int x, int y){
	int i;
	int j;
	for(i=0;i<14;i++){
		for(j=0;j<14;j++){
			LCD_SetPoint(x+i,y+j,Red);
		}
	}
}