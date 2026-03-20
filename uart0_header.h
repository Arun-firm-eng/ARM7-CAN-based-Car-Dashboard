#include <lpc21xx.h>

#include <stdio.h>

#define THRE (U0LSR&(1<<5))

#define RDR  (U0LSR&0x1)
 typedef unsigned char u8;
typedef signed char   s8;
typedef unsigned short int  u16;
typedef signed short   int  s16;
typedef unsigned int  u32;
typedef signed   int  s32;
typedef float f32;
typedef double f64;

void uart0_config(u32 baud)

{

	PINSEL0 |= 5;//P0.0=TXD0, P0.1=RXD0

	U0LCR=0x83;//DLAB=1, WORD LENGTH=8bits, PARITY=Disabled,No of Stop Bits=1

	switch(baud)	//setting baudrate

	{	

		case 4800:	U0DLL=195;break;//4800bps

		case 7200:	U0DLL=130;break;//7200bps

		case 9600:	U0DLL=195;break;//9600bps

		case 57600:	U0DLL=16;break;//9600bps

		case 115200:U0DLL=32;break;//@PCLK=60MHz

		default: 		U0DLL=195;//for PCLK=30MHz

	}	

	U0LCR=0x3;////DLAB=0, WORD LENGTH=8bits, PARITY=Disabled,No of Stop Bits=1

}


void uart0_tx(u8 data)

{

	U0THR=data; 

	while (THRE == 0);

}


u8 uart0_rx(void)
{
 while(!RDR);
 return U0RBR; 
}


void uart0_str(char *s)

{

	while(*s)

		uart0_tx(*s++);

}

void uart0_int(int n)
 {
  unsigned char arr[12];
  signed char i=0;
  if(n==0)
  uart0_tx('0');
  else
  {
   if(n<0)
   {
    uart0_tx('-');
	n=-n;
   }
   while(n>0)
   {
    arr[i++]=n%10;
	n/=10;
   }
   for(i=i-1;i>=0;i--)
   {
    uart0_tx(arr[i]+'0');
   }
  }
 }


void uart0_hex(u32 n)

{

	char buf[10];

	sprintf(buf,"%X",n);

	uart0_str(buf);

}


void uart0_float(float f)
{
 char buff[20];
 sprintf(buff,"%f",f);
 uart0_str(buff);
}

