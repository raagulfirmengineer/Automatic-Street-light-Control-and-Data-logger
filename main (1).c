#include<lpc21xx.h>
#include "lcd.h"
#include"i2c.h"
#define LED 1<<1
#define LDR 1<<8
#define IR 1<<20
#define SW 1<<7
unsigned int vehiclecount = 0;

int main()
{
 unsigned char count=0;
 IODIR0|=LED;
 lcd_init();
 i2c_init();
 lcd_cmd(0x80);
  lcd_string("AUTOMATIC STREET ");
    lcd_cmd(0xC0);
    lcd_string("LIGHT & TRAFFIC");
    delay1(3000);
    lcd_cmd(0x01);
    lcd_string("DATA LOGGER");
    delay1(3000);

   
IOSET0 = LED;
 while(1)
    {

        if(((IOPIN0&LDR))==0)    
IOSET0 = LED;      
        else
            IOCLR0 = LED;      
if((IOPIN0&IR)==0)
{
++vehiclecount;
delay(300);
//lcd_cmd(0xC0);
//lcd_integer(vehiclecount);
eeprom_write(0x50,0x00,vehiclecount);
}
        if((IOPIN0&SW)==0)  
        {
            delay(100);

            vehiclecount = eeprom_read(0x50,0x00);
            lcd_cmd(0x01);      
            lcd_cmd(0x80);
            lcd_string("VEHICLE COUNT:");
            lcd_cmd(0xC0);    
            lcd_integer(vehiclecount);
        }
    }
}