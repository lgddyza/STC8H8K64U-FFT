#include <Keys.h>

void Key_Init(void)
{
    P3M1 = 0x00;    // 设置为准双向口
    P3M0 = 0x00;
}

unsigned char Key_Read()
{
	unsigned char temp = 0;
	if(P32 == 0) temp = 1;
	if(P33 == 0) temp = 2;
	if(P36 == 0) temp = 3;
	if(P37 == 0) temp = 4;
	return temp;
}