#ifndef     __GLOBAL_H__
#define     __GLOBAL_H__

#include"config.h"

#define RECORD_STATE 0
#define PLAY_STATE   1

extern unsigned int  run_state;
extern unsigned  int r;

void delay_ms(unsigned int x);
void Delay10us(void)	;

#endif