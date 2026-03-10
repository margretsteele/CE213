#include "reg52.h"
int main()
{
	IE = 0x0082;
	TMOD = 0x0001;
	TH0 = 0x00FF;
	TL0 = 0x009C;
	TR0 = 0x0001;
	while(1)
	{
	}
	return 0;
}

void ISR_T0() interrupt 1
{
	char x;
	x = P2;
	TR0 = 0x0000;
	TH0 = 0x00FF;
	TL0 = 0x009C;
	P1 = x^0x0F;
	TR0 = 0x0001;
}