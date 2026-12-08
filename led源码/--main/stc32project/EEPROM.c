#include <STC32G.H>
#include <intrins.h>

	

void EEPROM_Init (void)
{
	EAXFR = 1;							//3.1.2允许读取XFR
	IAP_TPS = 11;						//16.1擦除等待时间控制寄存器，就是芯片频率去掉M的四舍五入

}

unsigned char EEPROM_Read (unsigned int addr)
{
	IAP_CONTR = 0x80;					//16.2.5 打开EEPROM，相当于1000 0000
	
	IAP_ADDRE = 0;	
	IAP_ADDRH = addr >> 8;				//高八位直接把地址往右挪八位，因为unsigned int arr是16个比特
	IAP_ADDRL = addr;					//低八位直接读取就行，因为寄存器只会读取最低的八位
	
	IAP_CMD = 1;						//命令寄存器，相当于001，就是读取的命令
	
	IAP_TRIG = 0x5A;					//这是16.2.4规定的，照着写吧！
	IAP_TRIG = 0xA5;
	
	_nop_();							//cpu跑的太快了！所以要让cpu慢一点，等eeprom准备好了再读取
	
	IAP_CONTR = 0;						//关闭EEPROM
	
	return IAP_DATA;					//data都在IAP_DATA里面呢

}

void EEPROM_Write (unsigned int addr, unsigned char data_e)
{
	EA = 0;								//必须关闭中断！
	
	IAP_CONTR = 0x80;
	
//擦除扇区
	IAP_ADDRE = 0;					
	IAP_ADDRH = addr >> 8;				
	IAP_ADDRL = addr;		

	IAP_CMD = 3;						//011擦除命令，擦除后的扇区为0xFF 1111 1111
	
	IAP_TRIG = 0x5A;					
	IAP_TRIG = 0xA5;
	
//写入
	IAP_ADDRE = 0;					
	IAP_ADDRH = addr >> 8;				
	IAP_ADDRL = addr;
	
	IAP_DATA = data_e;					//16.2.1规定的，写之前必须把数据放进去
	
	IAP_CMD = 2;						//010写入命令
	IAP_TRIG = 0x5A;					//这是16.2.4规定的，照着写吧！
	IAP_TRIG = 0xA5;
	
	IAP_CONTR = 0;
	
	EA = 1;
}

