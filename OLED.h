#ifndef _OLED__H_
#define _OLED__H_
  
	#define BRIGHTNESS  0xCF	
  #define X_WIDTH 	  128
  #define Y_WIDTH 	  64
   
	
	 void OLED_Set_Pos(unsigned char x, unsigned char y);
   void OLED_Fill(unsigned char bmp_dat);
	 void OLED_CLS(void);
	 void OLED_Init(void);
	 void OLED_P6x8Str(unsigned char x, y,unsigned char ch[]);
	 void OLED_P8x16Str(unsigned char x, y,unsigned char ch[],int len);
	 void OLED_P16x16Ch(unsigned char x, y, N);
   void OLED_Show(int x,int y,int counter);
	 void OLED_Update(int x,int y,int number);
	 void OLED_ShowCourse(void);
	 void OLED_ShowName(void);
	 void OLED_ShowRecord(void);
	 void OLED_ShowPlay(void);
	 void OLED_ShowR();
   void OLED_ShowUChar(unsigned char x, unsigned char y, unsigned char input);
	 void OLED_ShowUInt(unsigned char x, unsigned char y, unsigned int input);
#endif 