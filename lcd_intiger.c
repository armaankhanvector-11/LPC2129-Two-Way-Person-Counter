#include<lpc21xx.h>
#include"header.h"
int i,a[10];
void lcd_inti(int num)
{
if(num==0)
lcd_data('0');
if(num<0)
{
lcd_data('-');                      //num          12345
num=-num;
}
                       
if(num>0)
{
i=0;
for(num=num;num!=0;num=num/10)
{
a[i++]=num%10+'0';
}
for(i=i-1;i>=0;i--)
{
lcd_data(a[i]);
}
}

}
