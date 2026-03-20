#include <lpc21xx.h>
#include "delay.h"
#include "4BIT_LCD_header.h"
#include "UART_header.h"
char flag=0;
typedef unsigned char u8;
typedef signed char   s8;
typedef unsigned short int  u16;
typedef signed short   int  s16;
typedef unsigned int  u32;
typedef signed   int  s32;
typedef float f32;
typedef double f64;

#define SETBIT(WORD,BITPOS)         (WORD|=1<<BITPOS)
#define CLRBIT(WORD,BITPOS)         (WORD&=~(1<<BITPOS))
#define CPLBIT(WORD,BITPOS)         (WORD^=(1<<BITPOS))
#define WRITEBIT(WORD,BITPOS,BIT)   (BIT ? SETBIT(WORD,BITPOS): CLRBIT(WORD,BITPOS))
#define READBIT(WORD,BITPOS)        ((WORD>>BITPOS)&1)
#define CS 7

struct can2
	{
    u32 id;
		u32 dlc;
		u32 rtr;
		f32 a_byte;
		u32 b_byte;
}M1;


void spi_init(void)
{
	
	PINSEL0 |=0X00001500;
  
  S0SPCCR  = 150;// to set 100kbps(The SPI rate may be 
	              
	S0SPCR  = (1<<5|0x18); //spi module in master mode,and selecting mode 3...
                                 
	IODIR0 |= 1<<7;
}

u8 SPI0(u8 data)
{
   u8 stat;
   stat = S0SPSR;    //clear SPIF 
   S0SPDR = data;   // load spi tx reg
   while(READBIT(S0SPSR,7)==0); // wait for transmission to complete
   return S0SPDR;    // read data from SPI data reg, place into buffer 
}
	
   // reading the voltage from mcp3204...
f32 read_volt(u8 channelNo)
{
  u8 hByte,lByte;
  u32 adcVal=0;
   
  //select/activate chip 
  CLRBIT(IOPIN0,CS);
	
  SPI0(0x06);
  hByte = SPI0(channelNo<<6);
  lByte = SPI0(0x00);
	
	//de-select/de-activate chp
	SETBIT(IOSET0,CS);
  adcVal=((hByte&0x0f)<<8)|lByte;
  return ((adcVal*3.3)/4096);
}


	// CAN Initializing function....
void can_init(void)
{
  PINSEL1|=0X14000; // setting the pins 0.23 & 0.24 as RD2 And TD2...
	C2MOD=0X01; //Reset mode..
	AFMR=0X02; // Accepting the all msg without acceptance filtering..
	C2BTR=0X001C001D; // setting the BRP Value..
	C2MOD=0X00; //Normal mode...
}

  // CAN Transmitting function...
void can_tx(void)
{
 C2TID1=M1.id;
	C2TFI1|=(M1.dlc<<16);
	if(M1.rtr==0)
	{
 C2TFI1&=~(1<<30);
		C2TDA1=M1.a_byte;
		C2TDB1=M1.b_byte;
}
else
{
 C2TFI1|=(1<<30);
}
	C2CMR=(1<<0)|(1<<5);// Start the transmission and selecting the transmit buffer 1...
 // waiting for the transmission to complete...
while(!(C2GSR&(1<<3))); // waiting for transmit buffer to complete..
}

  // Timer interrupt function...
void tim_inter(void) __irq
{
    T1IR=0X01;
	uart0_str("C_tx");
	uart0_str("\r\n");
    if(flag==1)
	flag=0;
	else
	flag=1;
	
	VICVectAddr=0;
}
 void timer_inter(void)
{
	T1MCR=0X03;
	T1MR0=750000-1;
	
	VICIntSelect=0;
	VICVectCntl0=(0x20)|5;
	VICVectAddr0=(int)tim_inter;
	VICIntEnable=(1<<5);
	T1TCR=0X02;
	T1TCR=0X01;
}

int main()
{
    lcd_init();
	can_init();
	uart0_config();
	spi_init();
   timer_inter();
	
	M1.id=0x11; // id for spi node..
	M1.rtr=0;
	M1.dlc=4;
	lcd_str("CAN2 SPI_Node 2:");
	IOPIN0 |= 1<<7;//cs initially high
	while(1)
	{
		M1.a_byte=read_volt(0);

		uart0_str("voltage: ");
		uart0_float(M1.a_byte);
		uart0_str("\r\n");
		lcd_cmd(0xc0);
		lcd_str("Voltage: ");
		lcd_float(M1.a_byte);
		if(flag)
		can_tx();
}
}


