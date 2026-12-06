
#include <lpc17xx.h>
#include "uart.h"
#include "lcd.h"
#include "intreruppt.h"

/* Function declarations */
void GPIO_Config(void);
void LCD_Status_Display(void);
void GSM_Init(void);
void GSM_SendSMS(void);

/* Interrupt flag */
extern volatile unsigned int interrupt_flag;

int main()
{
    /* System clock configuration */
    pll_config();

    /* UART and GSM initialization */
    UART_Config();
    GSM_Init();

    /* GPIO configuration */
    GPIO_Config();

    /* LCD initialization */
    lcd_config();

    /* External interrupt configuration */
    extint0_config();

    /* Initial LCD status */
    LCD_Status_Display();

    while(1)
    {
        if(interrupt_flag == 1)
        {
            /* Fan OFF */
            LPC_GPIO2->FIOCLR = (1<<0);

            /* Both lights OFF */
            LPC_GPIO1->FIOCLR = (1<<19)|(1<<20);

            /* Buzzer OFF */
            LPC_GPIO2->FIOCLR = (1<<1);

            /* Update LCD */
            lcd_command_send(0x01);

            lcd_command_send(0x80);
            lcd_str_send((unsigned char *)"MANUAL OVERRIDE");

            lcd_command_send(0xC0);
            lcd_str_send((unsigned char *)"ALL OUTPUTS OFF");

            /* Send GSM SMS alert */
            GSM_SendSMS();

            /* Reset interrupt flag */
            interrupt_flag = 0;
        }
    }
}

/* GPIO Configuration */
void GPIO_Config(void)
{
    /* LED outputs */
    LPC_GPIO1->FIODIR |= (1<<19)|(1<<20);

    /* Initially LEDs OFF */
    LPC_GPIO1->FIOCLR = (1<<19)|(1<<20);

    /* DC motor output */
    LPC_GPIO2->FIODIR |= (1<<0);

    /* Initially motor OFF */
    LPC_GPIO2->FIOCLR = (1<<0);

    /* Buzzer output */
    LPC_GPIO2->FIODIR |= (1<<1);

    /* Initially buzzer OFF */
    LPC_GPIO2->FIOCLR = (1<<1);
}

/* Display initial appliance status */
void LCD_Status_Display(void)
{
    lcd_command_send(0x01);

    lcd_command_send(0x80);
    lcd_str_send((unsigned char *)"FAN:OFF L1:OFF");

    lcd_command_send(0xC0);
    lcd_str_send((unsigned char *)"L2:OFF SYSTEM OK");
}

/* GSM Initialization */
void GSM_Init(void)
{
    UART_str_send((unsigned char *)"AT\r\n");
    delay(1000);

    UART_str_send((unsigned char *)"ATE0\r\n");
    delay(1000);

    UART_str_send((unsigned char *)"AT+CMGF=1\r\n");
    delay(1000);
}

/* GSM SMS Alert */
void GSM_SendSMS(void)
{
    unsigned char number[] = "+91XXXXXXXXXX";

    unsigned char message[] =
        "ALERT! Manual Override Activated. "
        "Fan OFF, Light1 OFF, Light2 OFF.";

    /* SMS text mode */
    UART_str_send((unsigned char *)"AT+CMGF=1\r\n");
    delay(1000);

    /* Enter receiver mobile number */
    UART_str_send((unsigned char *)"AT+CMGS=\"");
    UART_str_send(number);
    UART_str_send((unsigned char *)"\"\r\n");

    delay(2000);

    /* Send SMS message */
    UART_str_send(message);

    /* CTRL+Z to submit SMS */
    UART_Data_Send(26);

    delay(5000);
}
