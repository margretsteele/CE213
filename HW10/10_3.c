
#include <reg52.h>

//interrupt vector table
void ISR_X0() interrupt 0  
{
	P2 = 0xAA;
}
	
int main()
{
	while(1)
	{
	}
}