#include "IIC.h"
#include <intrins.h>

#define I2CDelay() {_nop_();_nop_();_nop_();_nop_();}

/*产生I2C起始信号*/
void IIC_Start()
{
	I2C_SDA = 1;						
	I2C_SCL = 1;
	I2CDelay();
	I2C_SDA = 0; 						
	I2CDelay();
	I2C_SCL = 0;							
}
 
/*产生I2C结束信号*/
void IIC_Stop()
{
	I2C_SCL = 0;							
	I2C_SDA = 0;
	I2CDelay();
	I2C_SCL = 1; 							
	I2CDelay();
	I2C_SDA = 1;							
	I2CDelay();
}

/*I2C总线操作,dat为待写入字节，返回值为从机应答位的值*/
bit Write_IIC_Byte(unsigned char dat)
{
	bit ack;		   						
	unsigned char mask;						
 
	for(mask = 0x80; mask != 0; mask >>= 1)
	{
		if((mask & dat) == 0)			
			I2C_SDA = 0;
		else
			I2C_SDA = 1;
		I2CDelay();
		I2C_SCL = 1;  					
		I2CDelay();
		I2C_SCL = 0;						
	}
 
	I2C_SDA = 1;   				//设为输入口			
	I2CDelay();
	I2C_SCL = 1;  						
	ack = I2C_SDA;	      //读取器件响应信号，为0响应成功						
	I2CDelay();
	I2C_SCL = 0;							
 
	return ack;     								
}
