#include "Delay.h"
void Delay(uint16_t xms)		//@11.0592MHz
{
	while (xms){
		uint8_t i, j;

		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
		xms--;
	}
}

void Delay480us() {		//@11.0592MHz
	unsigned char i;
	_nop_();
	i = 218;
	while (--i);
}

void Delay60us() {		//@11.0592MHz
	unsigned char i;

	i = 25;
	while (--i);
}


void Delay420us() {		//@11.0592MHz
	unsigned char i;

	i = 191;
	while (--i);
}

void Delay10us() {		//@11.0592MHz
	unsigned char i;

	i = 2;
	while (--i);
}

void Delay50us() {		//@11.0592MHz
	unsigned char i;

	_nop_();
	i = 20;
	while (--i);
}
