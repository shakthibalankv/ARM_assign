#include<lpc21xx.h>
#include"uartheader.h"
#include"lcdheader.h"

int otp,flag=0;

void otp_generate(void) __irq
{
	EXTINT=0x01;
	T0PR=8000-1;
	T0TCR=0x01;
	otp=T0PC+1234;
	flag=1;
	VICVectAddr=0;
}

int main()
{
	UART0_CONFIG();
	LCD_INIT();
	PINSEL1|=1;
	VICIntSelect=0;
	
	VICVectCntl0=(1<<5)|14;
	VICVectAddr0=(unsigned long)otp_generate;
	
	EXTMODE=0x00;
	EXTPOLAR=0x00;
	
	VICIntEnable=1<<14;
	
	while(1)
	{
		if(flag==1)
		{
			flag=0;
			UART0_INT(otp);
			LCD_INT(otp);
		}
	}
}
