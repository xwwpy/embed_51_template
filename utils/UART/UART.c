#include "REG52.H"
/**
* @brief 串口初始化
*/
void ConfigUART(unsigned int baud){
	// 对于模式1默认是使用定时器1，并且必须为定时器1的模式2
	SCON = 0x50; // 配置串行控制寄存器为模式1
	PCON = 0; // 配置电源模式
	TMOD &= 0xF0;
	TMOD |= 0x20; // 使用8位自动重载模式 即当TL1溢出时，会直接置为为TH1的值
	TH1 = 256 - (11059200/12/32)/baud; // 计算波特率
	TL1 = TH1;
	ET1 = 0;
	TR1 = 1; // 定时器开始计时
	EA = 1; // 使能总中断
	ES = 1; // UART 中断使能
}

/**
* @brief 要发送的数据
*/

void UART_SendByte(unsigned char val)
{
	SBUF = val;
	while (TI == 0);
	TI = 0; // 必须通过软件复位
}