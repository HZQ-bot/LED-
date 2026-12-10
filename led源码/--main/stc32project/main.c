#include <STC32G.H>
#include "Delay.h"
#include "Timer0_Init.h"
#include "EEPROM.h"
#include "oled.h"
#include "IO_Init.h"


sbit LED = P1^0;
sbit KEY_S1 = P3^2;					//S1三档亮度
sbit KEY_S2 = P0^0;					//S2无极调光++
sbit KEY_S3 = P0^1;					//S3无极调光--

volatile unsigned char counter,compare;

char display_buf[20];

unsigned char save_compare;

static unsigned char OLED_refresh_compare = 255;

void Update_OLED(void)
{
	OLED_refresh_compare = compare;
	sprintf(display_buf,"%3d%%",(int)compare);
	OLED_ShowString(48,2,display_buf,16);
}

#define EEPROM_ADDR 0x0000	


void main()
{

	
	WTST = 0;  
    EAXFR = 1; 
    CKCON = 0; 
	
	IO_Init();

	
	EEPROM_Init();
	Timer0_Init();
	
	OLED_Init();
	OLED_Clear();
	OLED_ShowChinese(24,0,0,16);
	OLED_ShowChinese(40,0,1,16);
	OLED_ShowChinese(56,0,2,16);
	OLED_ShowChinese(72,0,3,16);
	OLED_ShowChinese(88,0,4,16);
	
	
	save_compare = EEPROM_Read(EEPROM_ADDR);		//read
	
	if (save_compare <= 100)						//防止读到乱七八糟的东西，如果是的话就用初始亮度30
	{
		compare = save_compare;
	}	else  {
		compare = 30;
	}
	
	
	
	while (1)
	{
		//按键S1三档调光
		if (KEY_S1 == 0)
		{
			Delay(10);
			if (KEY_S1 == 0)
			{
				if (compare <30)  {compare = 30;}
				else if (compare <60)  {compare = 60;}
				else if (compare <100)  {compare = 100;}
				else  {compare = 0;}
				
				while (KEY_S1 == 0);
				Delay(10);
				
				EEPROM_Write(EEPROM_ADDR,compare);
			}
			
			
		}
		//
		
		//按键S2无极调光++
		if (KEY_S2 == 0)
		{
			Delay(10);
			if (KEY_S2 == 0)
			{
				while (KEY_S2 == 0)
				{
					if (compare < 100)  {compare ++;  Update_OLED();}
					Delay(30);
				
				}
				Delay(10);
				
				EEPROM_Write(EEPROM_ADDR,compare);
			}
		}
		//
		
		//按键S3无极调光--
		if (KEY_S3 == 0)
		{
			Delay(10);
			if (KEY_S3 == 0)
			{
				while (KEY_S3 == 0)
				{
					if (compare > 0)  {compare --;  Update_OLED();}
					Delay(30);
				
				}
				Delay(10);
				
				EEPROM_Write(EEPROM_ADDR,compare);
			}
		}
		//
		
		if (compare != OLED_refresh_compare)
		{
			OLED_refresh_compare = compare;
			sprintf (display_buf,"%3d%%",(int)compare);
			OLED_ShowString(48,2,display_buf,16);
		}
		
		
		
	}
}


//模板作用：使能定时器0的中断，用于调节LED亮度,并且从该端口输出500hz的pwm
void Timer0_Isr(void) interrupt 1
{

	
	counter++;
	if (counter >= 100)	{counter = 0;}
	if (counter < compare)
	{
		LED = 1;
	}	else {
		LED = 0;
	}
	
}
//




