#define lcd_d 0xf<<14
#define Rs 1<<12
#define E 1<<13
void delay1(int);
void lcd_init(void);
void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_string(unsigned char*s);
void lcd_integer(int);
void delay1(int ms)
{
 T0PR=15000-1;
 T0TCR=0X01;
 while(T0TC<ms);
 T0TCR=0X03;
 T0TCR=0X00;
}
void lcd_init(void)
{
IODIR0|=lcd_d|Rs|E;
lcd_cmd(0x01);
lcd_cmd(0x02);
lcd_cmd(0x0c);
lcd_cmd(0x28);
lcd_cmd(0x80);
}
void lcd_cmd(unsigned char cmd)
{
IOCLR0=lcd_d;
IOSET0=(cmd&0xf0)<<10;
IOCLR0=Rs;
IOSET0=E;
delay1(2);
IOCLR0=E;

IOCLR0=lcd_d;
IOSET0=(cmd&0x0f)<<14;
IOCLR0=Rs;
IOSET0=E;
delay1(2);
IOCLR0=E;
}
void lcd_data(unsigned char d)
{
IOCLR0=lcd_d;
IOSET0=(d&0xf0)<<10;
IOSET0=Rs;
IOSET0=E;
delay1(2);
IOCLR0=E;

IOCLR0=lcd_d;
IOSET0=(d&0x0f)<<14;
IOSET0=Rs;
IOSET0=E;
delay1(2);
IOCLR0=E;
}
void lcd_string(unsigned char*s)
{
while(*s)
{
lcd_data(*s++);
}
}
void lcd_integer(int n)						 {
unsigned char arr[5];
signed i=0;
if(n==0)
{
lcd_data('0');
}
else
{
if(n<0)
{
lcd_data('-');
n=-n ;
}
while(n>0)
{
arr[i++]=n%10;
n=n/10;
}
for(i=i-1;i>=0;i--)
{
lcd_data(arr[i]+48);
}
}
}