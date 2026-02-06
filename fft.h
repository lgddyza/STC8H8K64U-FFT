#ifndef __FFT_H__
#define __FFT_H__

/* 核心寄存器定义 */
sfr P0     = 0x80;
sfr SP     = 0x81;
sfr DPL    = 0x82;
sfr DPH    = 0x83;
sfr S4CON  = 0x84;
sfr S4BUF  = 0x85;
sfr PCON   = 0x87;
sfr TCON   = 0x88;
sfr TMOD   = 0x89;
sfr TL0    = 0x8A;
sfr TL1    = 0x8B;
sfr TH0    = 0x8C;
sfr TH1    = 0x8D;
sfr AUXR   = 0x8E;
sfr INTCLKO= 0x8F;
sfr P1     = 0x90;
sfr P1M1   = 0x91;
sfr P1M0   = 0x92;
sfr P0M1   = 0x93;
sfr P0M0   = 0x94;
sfr P2M1   = 0x95;
sfr P2M0   = 0x96;
sfr CLK_DIV= 0x97;
sfr SCON   = 0x98;
sfr SBUF   = 0x99;
sfr S2CON  = 0x9A;
sfr S2BUF  = 0x9B;
sfr IRCBAND= 0x9F;
sfr P3     = 0xB0;
sfr P3M1   = 0xB1;
sfr P3M0   = 0xB2;
sfr P4M1   = 0xB3;
sfr P4M0   = 0xB4;
sfr IP2    = 0xB5;
sfr IP2H   = 0xB6;
sfr IPH    = 0xB7;
sfr IP     = 0xB8;
sfr S3CON  = 0xAC;
sfr S3BUF  = 0xAD;
sfr P5     = 0xC8;
sfr P5M1   = 0xC9;
sfr P5M0   = 0xCA;
sfr WDT_CONTR = 0xC1;
sfr ADC_CONTR = 0xBC;
sfr ADC_RES  = 0xBD;
sfr ADC_RESL = 0xBE;
sfr ADCCFG  = 0xDE;
sfr ADCTIM  = 0xDF;

/* 特殊功能位 */
sbit P10   = P1^0;
sbit P11   = P1^1;
sbit P12   = P1^2;
sbit P13   = P1^3;
sbit P14   = P1^4;
sbit P15   = P1^5;
sbit P16   = P1^6;
sbit P17   = P1^7;

sbit RI    = SCON^0;
sbit TI    = SCON^1;
sbit RB8   = SCON^2;
sbit TB8   = SCON^3;
sbit REN   = SCON^4;
sbit SM2   = SCON^5;
sbit SM1   = SCON^6;
sbit SM0   = SCON^7;

sbit IT0   = TCON^0;
sbit IE0   = TCON^1;
sbit IT1   = TCON^2;
sbit IE1   = TCON^3;
sbit TR0   = TCON^4;
sbit TF0   = TCON^5;
sbit TR1   = TCON^6;
sbit TF1   = TCON^7;

sbit EA    = IE^7;
sbit ES    = IE^4;
sbit ET1   = IE^3;
sbit EX1   = IE^2;
sbit ET0   = IE^1;
sbit EX0   = IE^0;

#endif