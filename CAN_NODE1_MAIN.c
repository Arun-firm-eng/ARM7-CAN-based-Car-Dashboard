                 /**********   CAN NODE 1  *************/
#include <lpc21xx.h>
#include "delay.h"
#include "uart0_header.h"
#include "4BIT_LCD_header.h"
#define ID1 0X11
#define ID2 0X22
#define SW1 (IOPIN0&(1<<18))
#define SW2 (IOPIN0&(1<<19))

typedef unsigned char u8;
typedef signed char   s8;
typedef unsigned short int  u16;
typedef signed short   int  s16;
typedef unsigned int  u32;
typedef signed   int  s32;
typedef float f32;
typedef double f64;
  
typedef struct can2
	{
    u32 id;
		u32 dlc;
		u32 rtr;
		u32 a_byte;
		u32 b_byte;
}can_msg;
	


	// CAN Initializing function....
void can_init(void)
{
  PINSEL1|=0X14000; // setting the pins 0.23 & 0.24 as RD2 And TD2...
	C2MOD=0X01; //Reset mode..
	AFMR=0X02; // Accepting the all msg without acceptance filtering..
	C2BTR=0X001C001D; // setting the BRP Value..
	C2MOD=0X00; //Normal mode...
}

void can_rx(can_msg *M1,can_msg *M2)
{
		 while(!(C2GSR&(0X01))); // Waiting till the receive buffer to get filled..
	
	if(C2RID==ID1)
	{
        M1->id=C2RID;
		M1->dlc=((C2RFS>>16)&0X0F);
		M1->rtr=((C2RFS>>30)&0X01);
		if(M1->rtr==0)
		{
      M1->a_byte=C2RDA;
			M1->b_byte=C2RDB;
}
}
else if(C2RID==ID2)
	{
        M2->id=C2RID;
		M2->dlc=((C2RFS>>16)&0X0F);
		M2->rtr=((C2RFS>>30)&0X01);
		if(M2->rtr==0)
		{
      M2->a_byte=C2RDA;
			M2->b_byte=C2RDB;
}
}

C2CMR=(1<<2); // Releasing the receive buffer...
}



void sw2_dis(can_msg M2) 
{	 lcd_cmd(0xc0);
    lcd_str("IR Count: ");
	uart0_str("count:");
	uart0_int(M2.a_byte);
	lcd_int(M2.a_byte);
		while(!SW2);

}

void sw1_dis(can_msg M1) 
{
lcd_cmd(0xc0);
    lcd_str("Volt: ");
	uart0_str("voltage:");
	uart0_float(M1.a_byte);
	lcd_int(M1.a_byte);
	lcd_str("V");
   	while(!SW1);
	
}


int main()
     { 
   	can_msg m1,m2;
    lcd_init();
	can_init();
	uart0_config(115200);
  
    lcd_str("Car dashboard:");
   delay_ms(2000);
  while(1)
	{
	if(!SW1)
	{
	 
	sw1_dis(m1); // displaying voltage value from node 2..
	}
	if(!SW2)
	{
	
	sw2_dis(m2); // displaying count from node 3...
	}

	// Continuously receiving message from two nodes..
    can_rx(&m1,&m2);

    }		
}

