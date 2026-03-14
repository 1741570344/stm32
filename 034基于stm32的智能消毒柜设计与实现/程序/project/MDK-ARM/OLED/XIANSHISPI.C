#include "xianshispi.h"
#include "oledfont.h"

void OLED_WR_Byte(unsigned char dat,unsigned char cmd)
{	
	unsigned char i;			  
	if(cmd) {OLED_DC(1);}
	else  {OLED_DC(0);	}	  
	OLED_CS(0);
	for(i=0;i<8;i++)
	{			  
		OLED_SCL(0);
		if(dat&0x80)
			{
		   OLED_SDIN(1);
			}
		else
		OLED_SDIN(0);
		OLED_SCL(1);
		dat<<=1;   
	}				 		  
	OLED_CS(1);
	OLED_DC(1);   	  
} 
void OLED_Set_Pos(unsigned char x, unsigned char y) 
{ 
	OLED_WR_Byte(0xb0+y,OLED_CMD);
	OLED_WR_Byte(((x&0xf0)>>4)|0x10,OLED_CMD);
	OLED_WR_Byte((x&0x0f)|0x01,OLED_CMD); 
}   	   
void OLED_Display_On(void)
{
	OLED_WR_Byte(0X8D,OLED_CMD);  //SET DCDC??
	OLED_WR_Byte(0X14,OLED_CMD);  //DCDC ON
	OLED_WR_Byte(0XAF,OLED_CMD);  //DISPLAY ON
}    
void OLED_Display_Off(void)
{
	OLED_WR_Byte(0X8D,OLED_CMD);  //SET DCDC??
	OLED_WR_Byte(0X10,OLED_CMD);  //DCDC OFF
	OLED_WR_Byte(0XAE,OLED_CMD);  //DISPLAY OFF
}		   			 	  
void OLED_Clear(void)  
{  
	unsigned char i,n;		    
	for(i=0;i<8;i++)  
	{  
		OLED_WR_Byte (0xb0+i,OLED_CMD);
		OLED_WR_Byte (0x00,OLED_CMD);     
		OLED_WR_Byte (0x10,OLED_CMD);        
		for(n=0;n<128;n++)OLED_WR_Byte(0x00,OLED_DATA); 
	}
}
void OLED_Clear2(void)  
{  
	unsigned char i,n;		    
	for(i=0;i<2;i++)  
	{  
		OLED_WR_Byte (0xb0+i,OLED_CMD);
		OLED_WR_Byte (0x02,OLED_CMD);    
		OLED_WR_Byte (0x10,OLED_CMD);       
		for(n=0;n<128;n++)OLED_WR_Byte(0xff,OLED_DATA); 
	} 
}
void OLED_ShowChar(unsigned char x,unsigned char y,unsigned int chr)
{      	
	unsigned int c=0,i=0;	
	c=chr-' ';			
	if(x>Max_Column-1){x=0;y=y+2;}
	if(SIZE==16)
	{
		OLED_Set_Pos(x,y);	
		for(i=0;i<8;i++)
		OLED_WR_Byte(F8X16[c*16+i],OLED_DATA);
		OLED_Set_Pos(x,y+1);
		for(i=0;i<8;i++)
		OLED_WR_Byte(F8X16[c*16+i+8],OLED_DATA);
	}
	else 
	{	
		OLED_Set_Pos(x,y+1);
		for(i=0;i<6;i++)
		{
			OLED_WR_Byte(F6x8[c][i],OLED_DATA);
		}
	}
}
void OLED_ShowChar111(unsigned char x,unsigned char y,unsigned int chr)
{      	
	unsigned int c=0,i=0;	
	c=chr-' ';			
	if(x>Max_Column-1){x=0;y=y+2;}
	if(SIZE==16)
	{
		OLED_Set_Pos(x,y);	
		for(i=0;i<8;i++)
		OLED_WR_Byte(~F8X16[c*16+i],OLED_DATA);
		OLED_Set_Pos(x,y+1);
		for(i=0;i<8;i++)
		OLED_WR_Byte(~F8X16[c*16+i+8],OLED_DATA);
	}
	else 
	{	
		OLED_Set_Pos(x,y+1);
		for(i=0;i<6;i++)
		{
			OLED_WR_Byte(~F6x8[c][i],OLED_DATA);
		}
	}
}
unsigned int oled_pow(unsigned char m,unsigned char n)
{
	unsigned int result=1;	 
	while(n--)result*=m;    
	return result;
}				  		  
void OLED_ShowNum(unsigned char x,unsigned char y,unsigned int num,unsigned char len,unsigned char no)
{         	
	unsigned char t,temp;
	unsigned char enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/oled_pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				
					OLED_ShowChar(x+8*t,y,' ');
				
				continue;
			}else enshow=1;  
		}
		if(!no) {
			OLED_ShowChar111(x+8*t,y,temp+'0');
		}
		else {
			OLED_ShowChar(x+8*t,y,temp+'0');
		}		
	}
} 
//????????
void OLED_ShowString(unsigned char x,unsigned char y,unsigned char *chr,unsigned char no)
{
	unsigned int j=0;
	while (chr[j]!='\0')
	{		
			if(no)
			{OLED_ShowChar(x,y,chr[j]);}
			else{OLED_ShowChar111(x,y,chr[j]);}
		
		x+=8;
		if(x>120){x=0;y+=2;}
		j++;
	}
}
void OLED_ShowCHinese(unsigned char x,unsigned char y,unsigned char z,unsigned char no,unsigned char no1)
{      			    
	unsigned char t,i,adder=0;
	if(no1)
	{
	for(i=0;i<z;i++)
	{

			OLED_Set_Pos(x+i*16,y);		for(t=0;t<16;t++){OLED_WR_Byte(Hzk[2*no+i*2][t],OLED_DATA);adder+=1;}
			OLED_Set_Pos(x+i*16,y+1);	for(t=0;t<16;t++){OLED_WR_Byte(Hzk[2*no+i*2+1][t],OLED_DATA);adder+=1;}	
	}	
  }
		else{
						for(i=0;i<z;i++)
				{

						OLED_Set_Pos(x+i*16,y);		for(t=0;t<16;t++){OLED_WR_Byte(~Hzk[2*no+i*2][t],OLED_DATA);adder+=1;}
						OLED_Set_Pos(x+i*16,y+1);	for(t=0;t<16;t++){OLED_WR_Byte(~Hzk[2*no+i*2+1][t],OLED_DATA);adder+=1;}	
				}	
		}
}
//void OLED_ShowCHinese1(unsigned char x,unsigned char y,unsigned char z,unsigned char no)
//{      			    
//	unsigned char t,i,adder=0;
//	for(i=0;i<z;i++)
//	{

//			OLED_Set_Pos(x+i*16,y);		for(t=0;t<16;t++){OLED_WR_Byte(Hzk1[2*no+i*2][t],OLED_DATA);adder+=1;}
//			OLED_Set_Pos(x+i*16,y+1);	for(t=0;t<16;t++){OLED_WR_Byte(Hzk1[2*no+i*2+1][t],OLED_DATA);adder+=1;}	
//	}						
//}
void OLED_DrawBMP(unsigned char x0, unsigned char y0,unsigned char x1, unsigned char y1,unsigned char *p)
{ 	
 	unsigned int j=0;
 	unsigned char x,y;
 	if(y1%8==0) y=y1/8;      
 	else y=y1/8+1;
	for(y=y0;y<y1;y++)
	{
		OLED_Set_Pos(x0,y);
   	 	for(x=x0;x<x1;x++)
	    {      
	    	OLED_WR_Byte(*p++,OLED_DATA);	    	
	    }
	}
} 				    
void OLED_Init(void) 
{
  HAL_Delay(1);
  OLED_RST(1);
	HAL_Delay(1);
	OLED_RST(0);
	HAL_Delay(1);
	OLED_RST(1); 
	HAL_Delay(1);
	OLED_WR_Byte(0xAE,OLED_CMD);//--turn off oled panel
	OLED_WR_Byte(0x02,OLED_CMD);//---set low column address
	OLED_WR_Byte(0x10,OLED_CMD);//---set high column address
	OLED_WR_Byte(0x40,OLED_CMD);//--set start line address  Set Mapping RAM Display Start Line (0x00~0x3F)
	OLED_WR_Byte(0x81,OLED_CMD);//--set contrast control register
	OLED_WR_Byte(0xCF,OLED_CMD); // Set SEG Output Current Brightness
	OLED_WR_Byte(0xA1,OLED_CMD);//--Set SEG/Column Mapping     
	OLED_WR_Byte(0xC8,OLED_CMD);//Set COM/Row Scan Direction   
	OLED_WR_Byte(0xA6,OLED_CMD);//--set normal display
	OLED_WR_Byte(0xA8,OLED_CMD);//--set multiplex ratio(1 to 64)
	OLED_WR_Byte(0x3f,OLED_CMD);//--1/64 duty
	OLED_WR_Byte(0xD3,OLED_CMD);//-set display offset	Shift Mapping RAM Counter (0x00~0x3F)
	OLED_WR_Byte(0x00,OLED_CMD);//-not offset
	OLED_WR_Byte(0xd5,OLED_CMD);//--set display clock divide ratio/oscillator frequency
	OLED_WR_Byte(0x80,OLED_CMD);//--set divide ratio, Set Clock as 100 Frames/Sec
	OLED_WR_Byte(0xD9,OLED_CMD);//--set pre-charge period
	OLED_WR_Byte(0xF1,OLED_CMD);//Set Pre-Charge as 15 Clocks & Discharge as 1 Clock
	OLED_WR_Byte(0xDA,OLED_CMD);//--set com pins hardware configuration
	OLED_WR_Byte(0x12,OLED_CMD);
	OLED_WR_Byte(0xDB,OLED_CMD);//--set vcomh
	OLED_WR_Byte(0x40,OLED_CMD);//Set VCOM Deselect Level
	OLED_WR_Byte(0x20,OLED_CMD);//-Set Page Addressing Mode (0x00/0x01/0x02)
	OLED_WR_Byte(0x02,OLED_CMD);//
	OLED_WR_Byte(0x8D,OLED_CMD);//--set Charge Pump enable/disable
	OLED_WR_Byte(0x14,OLED_CMD);//--set(0x10) disable
	OLED_WR_Byte(0xA4,OLED_CMD);// Disable Entire Display On (0xa4/0xa5)
	OLED_WR_Byte(0xA6,OLED_CMD);// Disable Inverse Display On (0xa6/a7) 
	OLED_WR_Byte(0xAF,OLED_CMD);//--turn on oled panel
	OLED_WR_Byte(0xAF,OLED_CMD); /*display ON*/ 
	OLED_Clear();
	OLED_Set_Pos(0,0); 	
}  


