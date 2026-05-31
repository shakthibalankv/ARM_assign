#include<lpc21xx.h>
#include"uartheader.h"
#include"lcdheader.h"

int main()
{
	int pos=0;
	unsigned char ch;
	UART0_CONFIG();
	LCD_INIT();
 while(1)
    {
        ch = UART0_RX();
        UART0_TX(ch);
        
        if(ch == 0x08)  // Backspace
        {
            if(pos > 0)
            {
                pos--;
                LCD_COMMAND(0x80 + pos);  
                LCD_DATA(' ');            
                LCD_COMMAND(0x80 + pos);  
            }
        }
        else
        {
            LCD_DATA(ch);
            pos++;
        }
    }
}
