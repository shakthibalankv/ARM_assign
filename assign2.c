#include<lpc21xx.h>
#include"uartheader.h"
#include"lcdheader.h"

int main()
{
	int pos=0;
	unsigned char ch;
	unsigned char b[16];
	UART0_CONFIG();
	LCD_INIT();
	while(1)
	{
		ch=UART0_RX();
		UART0_TX(ch);
		if(ch == 0x08)  // Backspace
        {
            if(pos > 0)
            {
                pos--;
							  b[pos]='\0';
                LCD_COMMAND(0x80 + pos);  
                LCD_DATA(' ');            
                LCD_COMMAND(0x80 + pos);  
            }
        }
		
		else if(ch==0x0D)
		{
			b[pos]='\0';
			LCD_COMMAND(0x80);
			LCD_STR(b);
			delay_sec(2);
			pos=0;
			LCD_COMMAND(0x01);
		}
		else
		{
			if(pos<16)
			{
			b[pos]=ch;
			pos++;
			}
		}
	}
}
