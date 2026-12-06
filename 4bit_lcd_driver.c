#include <lpc21xx.h>
#include "header.h"
void lcd_data(unsigned char data)
{
unsigned int temp;
IOCLR1=0x00fe0000;
temp=(data&0Xf0)<<16;
IOSET1=temp;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;

IOCLR1=0x00fe0000;
temp=(data&0X0f)<<20;
IOSET1=temp;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_cmd(unsigned char cmd)
{
unsigned int temp;
IOCLR1=0x00fe0000;
temp=(cmd&0Xf0)<<16;
IOSET1=temp;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;

IOCLR1=0x00fe0000;
temp=(cmd&0X0f)<<20;
IOSET1=temp;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}

void lcd_init(void)
{
IODIR1=0x00fe0000;
PINSEL1|=0x0;
lcd_cmd(0X02);
lcd_cmd(0x28);
lcd_cmd(0x0e);
}
