#include<lpc21xx.h>
#include"delay.h"
#define LCD_D 0xff
#define RS (1<<8)
#define E (1<<9)
void LCD_INIT(void);
void LCD_CMD(unsigned char cmd);
void LCD_DATA(unsigned char d);
void LCD_STR(unsigned char*);         //INITIALIZE THE STRING FUNCTION

int main()
{
	LCD_INIT();	
	LCD_CMD(0x80);
	LCD_STR("KISHANTH.S B.E");          //HERE SPACE WILL ALSO SHOW AND STRING DOES NOT STOP IF IT DETECTED SPACE 
}																			
void LCD_STR(unsigned char*str)
{
	int count=0;												
	while(*str)
	{
		count++;
		if(count==11)											//IF COUNT REACHES 11 THE CURSOR MOVE TO THE COth ADDRESS OF THE LCD i.E NEW LINE
		{
			LCD_CMD(0XC0);									//IT ACTIVATE THE 2ND ROW OF THE DISPLAY
		}
		LCD_DATA(*str++);									//ITS IS USED MOVE THE NEXT CHARACTER OF THE STRING				
		delay_millisecond(200);						//WAIT 200 MILLIESECOND TO PRINT THE NEXT CHARACTER
	}
}
void LCD_INIT(void)
{
	IODIR0=LCD_D | RS | E;		
	LCD_CMD(0x01);      	
	LCD_CMD(0x02);		  		
	LCD_CMD(0x0c);		
	LCD_CMD(0x38);		  
}
void LCD_CMD(unsigned char cmd)
{	  
	IOCLR0=LCD_D;					
	IOSET0=cmd;					
	IOCLR0=RS;						
	IOSET0=E;						
	delay_millisecond(2);
	IOCLR0=E;
}
void LCD_DATA(unsigned char d)
{
	IOCLR0=LCD_D;
	IOSET0=d;
	IOSET0=RS;
	IOSET0=E;
	delay_millisecond(2);
	IOCLR0=E;
}






