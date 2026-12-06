
#include <lpc21xx.h>
#include "header.h"

unsigned int count1=0,count2=0;
volatile unsigned int flag1=0,flag2=0;

void eint1_handler(void) __irq
{
    flag1=1;                  // ENTRY
    EXTINT=(1<<1);
    VICVectAddr=0;
}

void eint0_handler(void) __irq
{
    flag2=1;                  // EXIT
    EXTINT=(1<<0);
    VICVectAddr=0;
}

void ext_init(void)
{
    // EINT1 - P0.14      INP DIR    10
    PINSEL0=(PINSEL0 & ~(3<<28)) | (2<<28);

    // EINT0 - P0.16      INP DIR     1
    PINSEL1=(PINSEL1 & ~(3<<0)) | (1<<0);

    // Both edge triggered, rising edge
    EXTMODE=(EXTMODE & ~3) | 3;
    EXTPOLAR=(EXTPOLAR & ~3) | 3;

    // Clear pending interrupts
    EXTINT=3;

    // EINT1 - VIC source 15
    VICVectCntl0=15|(1<<5);
    VICVectAddr0=(unsigned int)eint1_handler;

    // EINT0 - VIC source 14
    VICVectCntl1=14|(1<<5);
    VICVectAddr1=(unsigned int)eint0_handler;

    VICIntSelect &= ~((1<<14)|(1<<15));

    // Enable both interrupts
    VICIntEnable |= (1<<14)|(1<<15);
}

int main()
{
    ext_init();
    lcd_init();

    while(1)
    {
        if(flag1==1)
        {
            count1++;
            flag1=0;
        }

        if(flag2==1)
        {
            count2++;
            flag2=0;
        }

        lcd_cmd(0x80);
        lcd_string("ENTRY = ");
        lcd_inti(count1);

        lcd_cmd(0xC0);
        lcd_string("EXIT = ");
        lcd_inti(count2);
    }
}
