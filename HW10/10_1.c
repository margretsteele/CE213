
int addStuff(int a, int b, int c, int d, int e);
void main()
{
	int f;
	int a = 0x05;
	int b = 0x06;
	int c = 0x42;
	int d = 0x09;
	int e = 0x07;
	f = addStuff(a, b, c, d, e);
}

int addStuff(int a, int b, int c, int d, int e)
{
	return (a+b+c+d+e);
}