//函数功能：延时函数，单位是1ms


#include <intrins.h>
void Delay(int X)	//@11.0592MHz
{
	unsigned long edata i;
	unsigned int count = 0;

	for (count = 0; count < X; count ++)
	{
		_nop_();
		_nop_();
		i = 2763UL;
		while (i) i--;
	}
	
}

////模板作用：使能定时器0的中断
//void Timer0_Isr(void) interrupt 1
//{
//	TL0 = 0xCD;				//设置定时初始值
//	TH0 = 0xD4;				//设置定时初始值
//	
//	
//}
