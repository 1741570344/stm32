#include "ds18b20.h"


void yanshi_dq(uint32_t i)
{
	while(i--);
}

/********DS18B20读数据*******/
uint8_t read()
{
static uint8_t a;
uint8_t i;
for(i=0;i<8;i++)
    {
			DQ(0);
			yanshi_dq(30);
			DQ(1);
			yanshi_dq(100);
			if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9)==1)
			{
				a=(a>>1)|0x80;
			}
			else
			{
				a=a>>1;
			}
			DQ(1);
			yanshi_dq(540);
	 }
	 return a;
}


/**********DS18B20写数据*********/
void write(uint16_t dat)
{
uint8_t i;
for(i=0;i<8;i++)
  {
		
		DQ(0);
		yanshi_dq(55);
		DQ(dat&0x01);
		yanshi_dq(720);
		DQ(1);
		dat=dat>>1;
		yanshi_dq(55);
  }
}

/********DS18B20初始化*********/
void int_ic()
{
			DQ(1);
			yanshi_dq(120);
			DQ(0);
			yanshi_dq(5900);
			DQ(1);
			yanshi_dq(360);
//			if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9)==1);
			yanshi_dq(5900);
			DQ(1);
			yanshi_dq(360);
}

/*********DS18B20操作读取温度********/
uint8_t caozuo()
{
		  static uint8_t k,l;
			int_ic();
			write(0xcc);
			write(0x44);
			yanshi_dq(330);
			int_ic();
			write(0xcc);
			write(0xbe);
			l=read();
			k=read();
			k<<=4;
			k|=(l&0xf0)>>4;
			return k;
}