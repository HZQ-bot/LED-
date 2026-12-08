#include <STC32G.H>
#include <S1pwm.h>
unsigned int main_gear;				//用于主函数的挡位
volatile unsigned char counter,compare;

void GEAR (void)
{
		main_gear = S1pwm();
		
		switch (main_gear)
		{
			case 0: compare = 0; break;
			case 1: compare = 30; break;
			case 2: compare = 60; break;
			case 3: compare = 100; break;






}
