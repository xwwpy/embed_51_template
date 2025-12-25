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