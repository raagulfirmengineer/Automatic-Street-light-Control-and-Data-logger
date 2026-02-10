typedef unsigned char U8;
 #define scl 0x00000010
 #define sda 0x00000040
 #define I2C_EN 6
 #define STA 5
 #define STO 4
 #define SI 3
 #define LOADVAL 75
 void delay(unsigned int ms)
 {
 T1PR=15000-1;
 T1TCR=0X01;
 while(T1TC<ms);
 T1TCR=0X03;
 T1TCR=0X00;
 }
 void i2c_init(void)
 {
 PINSEL0|=scl|sda;
 I2SCLL=LOADVAL;
 I2SCLH=LOADVAL;
 I2CONSET=1<<I2C_EN;
 }
 void i2c_start(void)
 {
  I2CONSET=1<<STA;
  while(((I2CONSET>>SI)&1)==0);
  I2CONCLR=1<<STA;
 }
 void i2c_write(U8 dat)
 {
 I2DAT=dat;
 I2CONCLR=1<<SI;
 while(((I2CONSET>>SI)&1)==0);
 }
 void i2c_stop(void)
 {
 I2CONSET=1<<STO;
 I2CONCLR=1<<SI;
 }
void eeprom_write(U8 slaveaddr,U8 waddr,U8 dat)
{
i2c_start();
i2c_write(slaveaddr<<1);
i2c_write(waddr);
i2c_write(dat);
i2c_stop();
delay(10);
 }
 void restart(void)
 {
 I2CONSET=1<<STA;
 I2CONCLR=1<<SI;
 while(((I2CONSET>>SI)&1)==0);
 I2CONCLR=1<<STA;
 }
 U8 nack(void)
 {
 I2CONSET=0X00;
 I2CONCLR=1<<SI;
 while(((I2CONSET>>SI)&1)==0);
 return I2DAT;
 }
U8 eeprom_read(U8 slaveaddr,U8 waddr)
{
U8 dat;
i2c_start();
i2c_write(slaveaddr<<1);
i2c_write(waddr);
restart();
i2c_write(slaveaddr<<1|1);
dat=nack();
i2c_stop();
return dat;
}