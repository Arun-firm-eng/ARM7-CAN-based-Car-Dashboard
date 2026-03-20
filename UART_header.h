#include <lpc21xx.h>
void uart0_config(void)
{
 PINSEL0|=0X05; // SELECTING P0.0 AS TX_D AND P0.1 AS RX_D
 U0LCR=0X83; // DLAB = 1 AND 8N1 DATA FRAME
 U0DLL=97; // 9600 BAUD RATE
 U0DLM=0;  
 U0LCR=0X03; // DLAB =0 
}

void uart0_tx (unsigned char tx_byte)
{
 while(!(U0LSR&(1<<5))); //WAITING TILL THR TO EMPTY
 U0THR=tx_byte;
}
unsigned char uart0_rx (void)
{
 while((U0LSR&1)==0); //WAITING TILL RBR TO RECEIVE
 return U0RBR;
}
void uart0_str(unsigned char *str)
{
 while(*str)
 {
  uart0_tx(*str++);
 }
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

 
 void uart0_float(float n)
{
	
 int i=0,f,j=0;
	int cnt;	
	int arr[12];
	float temp;
	unsigned char flag=1;
	
	if(n>0&&n<10)
	{
  temp=1000.0;
		cnt=1;
}else if(n>=10.0&&n<100.0)
{
 temp=100.0;
	cnt=2;
}
else if(n>=100.0&&n<1000.0)
{
 temp=10.0;
	cnt=3;
}
f=n*temp;
while(f>0)
{
 arr[i++]=f%10;
	f/=10;
}

for(i=i-1;i>=0;i--)
{
 if(j==cnt&&flag)
 {
 uart0_tx('.');
	 i++; flag=0;
}
else
{
 uart0_tx(arr[i]+'0');
}
j++;
}
}
