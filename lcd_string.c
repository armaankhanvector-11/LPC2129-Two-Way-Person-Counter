#include <lpc21xx.h>
#include "header.h"
void lcd_string(char *ptr)
{
while(*ptr!=0)
{
lcd_data(*ptr);
ptr++;
}
}

