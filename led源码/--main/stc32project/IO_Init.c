#include <STC32G.H>
void IO_Init(void)
{
	P1M0 = 0x01; P1M1 = 0x00;			//p1.0设置为推挽输出
    P3M0 = 0x00; P3M1 = 0x04; 			//p3.2设置为高阻输入
    P2M0 = 0x00; P2M1 = 0x00; 			//p2.2&p2.1设置为准双向口
	P0M0 = 0x00; P0M1 = 0x03; 			//p0.0%p0.1配置为高阻输入

	






}