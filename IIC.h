#ifndef _IIC__H_
#define _IIC__H_

#include"STC8.h"

sbit I2C_SCL=P1^1; //串行时钟
sbit I2C_SDA=P1^3; //串行数据

extern void IIC_Start();
extern void IIC_Stop();
extern bit Write_IIC_Byte(unsigned char IIC_Byte);

#endif /* IIC_H_ */
