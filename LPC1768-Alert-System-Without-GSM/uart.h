#include<lpc17xx.h>
void UART_Config(void);
void UART_Data_Send(unsigned char);
unsigned char UART_Data_read(void);
void UART_str_send(unsigned char *);

void UART_Config(void)
{
		LPC_SC->PCONP|=(1<<3);
		LPC_SC->PCLKSEL0&=~(3<<6);
		LPC_PINCON->PINSEL0&=~(3<<4);
		LPC_PINCON->PINSEL0|=(1<<4);
		LPC_PINCON->PINSEL0&=~(3<<6);
		LPC_PINCON->PINSEL0|=(1<<6);
		LPC_UART0->LCR=(1<<0)|(1<<1)|(1<<7);
		LPC_UART0->DLL=125;    //9600
		LPC_UART0->DLM=0;
		LPC_UART0->FDR=(1<<0)|(15<<4);  //0X41
		LPC_UART0->FCR|=(1<<0);
		LPC_UART0->LCR&=~(1<<7);
}
void UART_Data_Send(unsigned char data)
{
		while(!(LPC_UART0->LSR&(1<<5)));
		LPC_UART0->THR=data;

}
void UART_str_send(unsigned char *ptr)
{
		while(*ptr!='\0')
		{
			UART_Data_Send(*ptr);
			ptr++;
		}
}
unsigned char UART_Data_read(void)
{
	unsigned char data;
	while(!(LPC_UART0->LSR&(1<<0)));
	data=(LPC_UART0->RBR);
return data;
}
