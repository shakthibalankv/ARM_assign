#include<lpc21xx.h>
#include"lcdheader.h"
#include"uartheader.h"

#define LED 0xff<<4
int temp,flag=0;
char ch;

void UART0_INTE(void) __irq
{
	temp=U0IIR;
	if((temp&0x0E)==(0x04))
	{
		ch=U0RBR;
		flag=1;
	}
	VICVectAddr=0;
}

int main()
{
	signed int i;
	IODIR0|=LED;
	UART0_CONFIG();
	VICIntSelect=0;
	
	VICVectCntl0=(1<<5)|6;
	VICVectAddr0=(unsigned long)UART0_INTE;
	
	U0IER=(1<<0);
	
	VICIntEnable=1<<6;
	
	while(1)
	{
		if(flag==1)
		{
			flag=0;
			if(ch=='1')
			{
				for(i=11;i>=4;i--)
				{
					IOSET0=1<<i;
					delay_sec(1);
					IOCLR0=1<<i;
				}
			}
			else if(ch=='2')
			{
				for(i=4;i<=11;i++)
				{
					IOSET0=1<<i;
					delay_ms(500);
					IOCLR0=1<<i;
				}
			}
			else
			{
				UART0_STR("INVALID INPUT PRESS 1 OR 2");
			}
		}
	}
}
