#include "reg52.h"
int main()
{
	char x;
	x = P2;
	x = ((x & 0xf0) >> 4) | ((x & 0x0f) << 4);
	P0 = x;

	return 0;
}
