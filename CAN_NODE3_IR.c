#include <lpc21xx.h>
#include "delay.h"
#include "4BIT_LCD_header.h"
#include "UART_header.h"
#define IR (IOPIN0&(1<<19))

typedef unsigned char u8;
typedef signed char   s8;
typedef unsigned short int  u16;
typedef signed short   int  s16;
typedef unsigned int  u32;
typedef signed   int  s32;
typedef float f32;
typedef double f64;

u32 cnt=0;

 struct can2
	{
        u32 id;
		u32 dlc;
		u32 rtr;
		u32 a_byte;
	
    }m1;


	// CAN Initializing function....
void can_init(void)
{
  PINSEL1|=0X14000; // setting the pins 0.23 & 0.24 as RD2 And TD2...
	C2MOD=0X01; //Reset mode..
	AFMR=0X02; // Accepting the all msg without acceptance filtering..
	C2BTR=0X001C001D; // setting the BRP Value..
	C2MOD=0X00; //Normal mode...
}

void can_tx(void)
{
 m1.a_byte=cnt; // assign the current count value to the a_byte..
 uart0_str("count_th_can:");  
 uart0_int(cnt);
 uart0_str("\r\n");                                      
 C2TID1=m1.id;
 C2TFI1|=(m1.dlc<<16);

	if(m1.rtr==0)
	{
 C2TFI1&=~(1<<30);
		C2TDA1=m1.a_byte;
	
}
else
{
 C2TFI1|=(1<<30);
}
	C2CMR=(1<<0)|(1<<5);// Start the transmission and selecting the transmit buffer 1...

 // waiting for the transmission to complete...
while(!(C2GSR&(1<<3))); // waiting for transmit buffer to complete..

}

 void tim_inter(void) __irq
{
    T1IR=0X01;
	
	// Transmitting the count value for every 400ms....
	can_tx();
	
	VICVectAddr=0;
}
void timer_inter(void)
{

	T1MCR=0X03;
	T1MR0=3550000-1;
	
	VICIntSelect=0;

	VICVectCntl0=(0x20)|5;
	VICVectAddr0=(int)tim_inter;

	VICIntEnable=(1<<5);
	T1TCR=0X02;
	T1TCR=0X01;

}


  // CAN Transmitting function...


int main()
{

    lcd_init();
	can_init();
	uart0_config();
	timer_inter();

	m1.id=0x22; // id for IR node..
	m1.rtr=0;
	m1.dlc=4;
   lcd_str("Count value:");  	

	while(1)
  {
   uart0_str("count:");
   uart0_int(cnt);
   uart0_str("\r\n");
   lcd_cmd(0xc0); 
   lcd_int(cnt);   
    while(IR);
	delay_ms(500);
	cnt++;
	while(!IR);
	if(cnt==31)
	cnt=0;
   }

}
