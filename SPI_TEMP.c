#include<lpc21xx.h>
#include "4_bit.h"
void spi_init(void);
float read(char);
char spio(char); 

int main()
{
	float f;
	spi_init();
	lcd_init();
	IOSET0=1<<7;
	while(1)
	{
		f=read(0);
		cmd(0xc0);
		string("temp :");
		floate(f);
		delay(500);
	}
}
void spi_init(void)
{
	PINSEL0 |=0X001500;
	IODIR0 |=1<<7;
	S0SPCCR=150;
	S0SPCR =0X38;
}
float read(char ch)
{
	char h,l;
	int a;
	IOCLR0=1<<7;
	spio(0x06);
	h=spio(ch<<7);
	l=spio(0x00);
	IOSET0=1<<7;
	a=((h&0x0f)<<8)|l;
	return (((a*3.3)/4096)*100);
}
char spio(char s)
{
	S0SPDR=s;
	while(((S0SPSR>>7)&1)==0);
	return S0SPDR;
}

