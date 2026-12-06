//WAP Configure the UART Baud rate is 9600 Send the One character or Display on the UART terminal one Character
//NOTE : To access the UARTn registers we need to use the Name of the Pointer to a structure Variable is ***LPC_UARTn***

#include<lpc17xx.h>
#include"lcd.h"
void UART_Config(void);
void UART_Data_send(unsigned char );
int main()
{
	pll_config();
	UART_Config();
	while(1)
	{
		UART_Data_send('A');	
		delay(1000);
	}
}
void UART_Config(void)
{
		LPC_SC->PCONP|=(1<<3);   // Providing the Power Supply 
		LPC_SC->PCLKSEL0&=~(3<<6); //Select the PCLK value CCLK/4
		LPC_PINCON->PINSEL0&=~(3<<4);     //TXD   P0.2
		LPC_PINCON->PINSEL0|=(1<<4);
		LPC_PINCON->PINSEL0&=~(3<<6);     //RXD   P0.3
		LPC_PINCON->PINSEL0|=(1<<6);      
		LPC_UART0->LCR=(1<<0)|(1<<1)|(1<<7);    //Selecting the 8 bit 
		LPC_UART0->DLL=125;           //9600 Baud rate 
		LPC_UART0->DLM=0; 
		LPC_UART0->FDR=(1<<0)|(4<<4);   //Lode the M value and N value 
		LPC_UART0->FCR|=(1<<0);     //Enable the FIFO 
		LPC_UART0->LCR&=~(1<<7);  //Disable the DLAB bit 
}
void UART_Data_send(unsigned char data)
{
		while(!(LPC_UART0->LSR&(1<<6)));
		LPC_UART0->THR=data;
}
