#include<lpc17xx.h>
#include<stdio.h>
#define RS  (1<<10)
#define EN  (1<<11)
#define LCD_DATA_PINs	(0XFF<<15)
void lcd_config(void);
void pll_config(void);
void lcd_command_send(unsigned char );
void lcd_data_send(unsigned char );
void delay(unsigned int );
void lcd_str_send(unsigned char  *);
void lcd_float_send(unsigned int );
void lcd_config(void)
{
	LPC_GPIO0->FIODIR=RS|EN|LCD_DATA_PINs;
	lcd_command_send(0X38);
	lcd_command_send(0X06);
	lcd_command_send(0X0E);
	lcd_command_send(0X01);
}
void lcd_command_send(unsigned char  cmd)
{
		LPC_GPIO0->FIOCLR=LCD_DATA_PINs;
		LPC_GPIO0->FIOSET=(cmd<<15);
		LPC_GPIO0->FIOCLR=RS;
		LPC_GPIO0->FIOSET=EN;
		delay(300);
		LPC_GPIO0->FIOCLR=EN;
		delay(300);
}
void lcd_data_send(unsigned char  data)
{
		LPC_GPIO0->FIOCLR=LCD_DATA_PINs;
		LPC_GPIO0->FIOSET=(data<<15);
		LPC_GPIO0->FIOSET=RS;
		LPC_GPIO0->FIOSET=EN;
		delay(300);
		LPC_GPIO0->FIOCLR=EN;
		delay(300);
}
void  lcd_str_send(unsigned char *str)
{
		while(*str!='\0')
		{			
			 lcd_data_send(*str);
			str++;
		}
}
void lcd_float_send(unsigned int num)
{
	char array[40];
	sprintf((char *)array,"%u",num);
	lcd_str_send((unsigned char *)array);
}		

void SystemInit(void)
{
	
}
void delay(unsigned int ms)
{
	int i,j;
	for(i=0;i<ms;i++)
	for(j=0;j<500;j++);
}
void pll_config(void)
{
	LPC_SC->SCS|=(1<<5);
	LPC_SC->SCS&=~(1<<4);
	LPC_SC->PLL0CON&=~(1<<0);
	while(!(LPC_SC->SCS&(1<<6)));
	LPC_SC->CLKSRCSEL&=~(3<<0);
	LPC_SC->CLKSRCSEL|=(1<<0);
	LPC_SC->PLL0CFG=(11<<0)|(0<<16);
	LPC_SC->PLL0CON|=(1<<0);
	LPC_SC->PLL0FEED=0XAA;
	LPC_SC->PLL0FEED=0X55;
	while(!(LPC_SC->PLL0STAT&(1<<26)));
	LPC_SC->CCLKCFG=2;
	LPC_SC->PLL0CON=(1<<0)|(1<<1);
	LPC_SC->PLL0FEED=0XAA;
	LPC_SC->PLL0FEED=0X55;
}
