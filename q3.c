#include <at89c5131.h>
#include "lcd.h"

unsigned char seconds_0=0,seconds_1=0,minutes_0=0,minutes_1=0;
unsigned int count;
unsigned char time[5];

void timer0_isr () interrupt 1
{
	TR0=0;
	TH0=0x0FF;
	TL0=0x0C4;
	count=count+1;
	TR0=1;
}


void main()
{
	lcd_init();
	lcd_cmd(0x80);													//Move cursor to first line
  msdelay(4);
  lcd_write_string("      TIME:     ");
	ET0 = 1;
	EA = 1;
  TMOD=0x05;
	count=0;
	TH0=0x0FF;
	TL0=0x0C4;
	while(1)
		
	{
	  P1=0x0F;
		if(P1_0==0)
			TR0=0;
	else
		{
	    TR0=1;
			seconds_0=48+count%10;
			seconds_1=48+(count/10)%6;
			minutes_0=48+(count/60)%10;
			minutes_1=48+(count/600)%6;
			lcd_cmd(0xC6);
			msdelay(4);
			time[0]=minutes_1;
		  time[1]=minutes_0;
			time[2]=58;
			time[3]=seconds_1;
			time[4]=seconds_0;
			lcd_write_string(time);
	 }			
	}	
}