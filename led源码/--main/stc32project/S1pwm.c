//函数功能：按下S1调光至30% 60% 100%
#include <STC32G.H>
#include "Delay.h"

unsigned char gear = 0;		//灯光挡位

int S1pwm (void)
{
	
	
	if (P30 == 0)	
	{
		Delay(20); 
		while(P30 == 0); 
		Delay(20);
		gear++;
		
		if (gear >= 4)
		{
			gear = 0;
		}
	}
	
	return gear;
	
}


