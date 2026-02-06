#include"IIC.h"
#include"OLED.h"
//#include"delay.h"
#include"font.h"
#include<string.h>
#include<stdio.h>
#include"Global.h"

void OLED_ShowCourse(void)
{
  int i,start = 5;
	for(i=0;i<7;i++)
	   OLED_P16x16Ch(start+i*17,0,i+1);
}

void OLED_ShowName(void)
{
 
	 OLED_P16x16Ch(0,1,16);
	 OLED_P16x16Ch(16,1,17);
	 OLED_P16x16Ch(32,1,18);
	 OLED_P8x16Str(48,1,"0.2%",4);
	 //OLED_P16x16Ch(112,3,10);
}

void OLED_ShowR()
{
   static unsigned int last_r=0;
	 unsigned char code mess1[]="R=";
	 unsigned char code mess2[]="k";
	 unsigned char rdata[6]; 
   if(last_r!=r)
	 {		 
	    OLED_P8x16Str(1, 6,mess1,strlen(mess1));
	    sprintf(rdata,"%.1f",100.0*r/4095);
		  OLED_P8x16Str(10, 6,rdata,strlen(rdata));
      OLED_P8x16Str(45, 6,mess2,strlen(mess2));
		  last_r = r;
	 }
}

void OLED_ShowRecord(void)
{
   OLED_P16x16Ch(90,6,11);
	 OLED_P16x16Ch(106,6,12);
	 
}

void OLED_ShowPlay(void)
{
   OLED_P16x16Ch(90,6,15);
	 OLED_P16x16Ch(106,6,12);
	
}

void OLED_Update(int x,int y,int number)
{
  static int last_number = -1;
	if(last_number!=number)
		 OLED_Show(x,y,number);
	last_number = number;
}

void OLED_Show(int x,int y,int counter)
{
	 unsigned char xdata tmess[]= "xx";
	 	 
	 tmess[0] = counter/10 + 0x30;
	 tmess[1] = counter%10 + 0x30;
	 OLED_P8x16Str(x, y,tmess,strlen(tmess));
}

/*********************OLED写数据************************************/ 
void OLED_Write_Data(unsigned char Data)
{
	IIC_Start();
	Write_IIC_Byte(0x78);
	Write_IIC_Byte(0x40);			//write data
	Write_IIC_Byte(Data);
	IIC_Stop();
}

/*********************OLED写命令************************************/
void OLED_Write_Command(unsigned char Command)
{
	IIC_Start();
	Write_IIC_Byte(0x78);            //Slave address,SA0=0
	Write_IIC_Byte(0x00);			       //write command
	Write_IIC_Byte(Command);
	IIC_Stop();
}

/*********************OLED 设置坐标************************************/
void OLED_Set_Pos(unsigned char x, unsigned char y) 
{ 
	OLED_Write_Command(0xb0+y);
	OLED_Write_Command(((x&0xf0)>>4)|0x10);
	OLED_Write_Command((x&0x0f)|0x01);
} 
/*********************OLED全屏************************************/
void OLED_Fill(unsigned char bmp_dat) 
{
	unsigned char y,x;
	for(y=0;y<8;y++)
	{
		OLED_Write_Command(0xb0+y);
		OLED_Write_Command(0x00);
		OLED_Write_Command(0x10);
		for(x=0;x<X_WIDTH;x++)
		    OLED_Write_Data(bmp_dat);
	}
}
/*********************OLED复位************************************/
void OLED_CLS(void)
{
	unsigned char y,x;
	for(y=0;y<8;y++)
	{
		OLED_Write_Command(0xb0+y);
		OLED_Write_Command(0x01);
		OLED_Write_Command(0x10);
		for(x=0;x<X_WIDTH;x++)
		OLED_Write_Data(0);
	}
}
/*********************OLED初始化************************************/
void OLED_Init(void)
{
	P1M1 = 0x00;
	P1M0 = 0x00;
	
	OLED_Write_Command(0xae);//--turn off oled panel
	OLED_Write_Command(0x00);//---set low column address
	OLED_Write_Command(0x10);//---set high column address
	OLED_Write_Command(0x40);//--set start line address  Set Mapping RAM Display Start Line (0x00~0x3F)
	OLED_Write_Command(0x81);//--set contrast control register
	OLED_Write_Command(BRIGHTNESS); // Set SEG Output Current Brightness
	OLED_Write_Command(0xa1);//--Set SEG/Column Mapping     0xa0左右反置 0xa1正常
	OLED_Write_Command(0xc8);//Set COM/Row Scan Direction   0xc0上下反置 0xc8正常
	OLED_Write_Command(0xa6);//--set normal display
	OLED_Write_Command(0xa8);//--set multiplex ratio(1 to 64)
	OLED_Write_Command(0x3f);//--1/64 duty
	OLED_Write_Command(0xd3);//-set display offset	Shift Mapping RAM Counter (0x00~0x3F)
	OLED_Write_Command(0x00);//-not offset
	OLED_Write_Command(0xd5);//--set display clock divide ratio/oscillator frequency
	OLED_Write_Command(0x80);//--set divide ratio, Set Clock as 100 Frames/Sec
	OLED_Write_Command(0xd9);//--set pre-charge period
	OLED_Write_Command(0xf1);//Set Pre-Charge as 15 Clocks & Discharge as 1 Clock
	OLED_Write_Command(0xda);//--set com pins hardware configuration
	OLED_Write_Command(0x12);
	OLED_Write_Command(0xdb);//--set vcomh
	OLED_Write_Command(0x40);//Set VCOM Deselect Level
	OLED_Write_Command(0x20);//-Set Page Addressing Mode (0x00/0x01/0x02)
	OLED_Write_Command(0x02);//
	OLED_Write_Command(0x8d);//--set Charge Pump enable/disable
	OLED_Write_Command(0x14);//--set(0x10) disable
	OLED_Write_Command(0xa4);// Disable Entire Display On (0xa4/0xa5)
	OLED_Write_Command(0xa6);// Disable Inverse Display On (0xa6/a7) 
	OLED_Write_Command(0xaf);//--turn on oled panel
	OLED_Fill(0x00); //初始清屏
	//OLED_Set_Pos(0,0);
} 
/***************功能描述：显示6*8一组标准ASCII字符串	显示的坐标（x,y），y为页范围0～7****************/
void OLED_P6x8Str(unsigned char x, y,unsigned char  ch[])
{
	unsigned char c=0,i=0,j=0;
	while (ch[j]!='\0')
	{
		c =ch[j]-32;
		if(x>126)
       {x=0;y++;}
		OLED_Set_Pos(x,y);
		for(i=0;i<6;i++)
		   OLED_Write_Data(F6x8[c][i]);
		x+=6;
		j++;
	}
}
/*******************功能描述：显示8*16一组标准ASCII字符串	 显示的坐标（x,y），y为页范围0～7****************/
void OLED_P8x16Str(unsigned char x, y,unsigned char xdata ch[],int len)
{
	unsigned char c=0,i=0,j=0;
	for(j=0;j<len;j++)
	{
		c =ch[j]-32;
		if(x>120)
      {x=0;y++;}
		OLED_Set_Pos(x,y);
		for(i=0;i<8;i++)
		  OLED_Write_Data(F8X16[c*16+i]);
		OLED_Set_Pos(x,y+1);
		for(i=0;i<8;i++)
		  OLED_Write_Data(F8X16[c*16+i+8]);
		x+=8;
	}
}
/*****************功能描述：显示16*16点阵  显示的坐标（x,y），y为页范围0～7****************************/
void OLED_P16x16Ch(unsigned char x, y, N)
{
	unsigned char wm=0;
	unsigned int adder=32*N;
	OLED_Set_Pos(x , y);
	for(wm = 0;wm < 16;wm++)
	{
		OLED_Write_Data(F16x16[adder]);
		adder += 1;
	}
	OLED_Set_Pos(x,y + 1);
	for(wm = 0;wm < 16;wm++)
	{
		OLED_Write_Data(F16x16[adder]);
		adder += 1;
	} 	  	
}

/*********************显示3位十进制unsigned char************************************/
void OLED_ShowUChar(unsigned char x, unsigned char y, unsigned char input)
{
    unsigned char str[4];  // 3位数 + 结束符
    unsigned char temp[4];
    unsigned char i = 0, j = 0, idx = 0;
    
    // 转换为字符串（倒序存储）
    do
    {
        temp[i++] = (input % 10) + '0';
        input /= 10;
    } while(input > 0);
    
    // 处理位数不足3位的情况，前面补空格
    while(i < 3)
    {
        temp[i++] = ' ';  // 补空格
    }
    
    // 反转字符串
    for(j = 0; j < i; j++)
    {
        str[j] = temp[i - 1 - j];
    }
    str[3] = '\0';  // 固定长度为3
    
    OLED_P8x16Str(x, y, str, 3);
}

/*********************显示4位十进制unsigned int************************************/
void OLED_ShowUInt(unsigned char x, unsigned char y, unsigned int input)
{
    unsigned char str[5];  // 4位数 + 结束符
    
    if(input >= 1000)
    {
        // 四位数
        str[0] = (input / 1000) + '0';
        str[1] = ((input / 100) % 10) + '0';
        str[2] = ((input / 10) % 10) + '0';
        str[3] = (input % 10) + '0';
    }
    else if(input >= 100)
    {
        // 三位数
        str[0] = ' ';
        str[1] = (input / 100) + '0';
        str[2] = ((input / 10) % 10) + '0';
        str[3] = (input % 10) + '0';
    }
    else if(input >= 10)
    {
        // 两位数
        str[0] = ' ';
        str[1] = ' ';
        str[2] = (input / 10) + '0';
        str[3] = (input % 10) + '0';
    }
    else
    {
        // 一位数
        str[0] = ' ';
        str[1] = ' ';
        str[2] = ' ';
        str[3] = (input % 10) + '0';
    }
    str[4] = '\0';
    
    OLED_P8x16Str(x, y, str, 4);
}
