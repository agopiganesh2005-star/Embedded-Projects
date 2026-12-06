
#include <lpc17xx.h>
#include "uart.h"
#include "lcd.h"
#include "intreruppt.h"
/* Function declarations */
void GPIO_Config(void);
void LCD_Status_Display(void);

/* Interrupt flag declared in intreruppt.c */
extern volatile unsigned int interrupt_flag;

int main()
{
    /* System clock configuration */
    pll_config();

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

#include <lpc17xx.h>
#include "intreruppt.h"

volatile unsigned int interrupt_flag = 0;

void extint0_config(void)
{
    /* Select P2.10 as EINT0 */
    LPC_PINCON->PINSEL4 &= ~(3<<20);
    LPC_PINCON->PINSEL4 |= (1<<20);

    /* Internal pull-up */
    LPC_PINCON->PINMODE4 &= ~(3<<20);

    /* Edge-sensitive triggering */
    LPC_SC->EXTMODE |= (1<<0);

    /* Falling-edge triggering */
    LPC_SC->EXTPOLAR &= ~(1<<0);

    /* Clear pending interrupt */
    LPC_SC->EXTINT = (1<<0);

    /* NVIC priority */
    NVIC_SetPriority(EINT0_IRQn, 2);

    /* Enable interrupt */
    NVIC_EnableIRQ(EINT0_IRQn);
}
void EINT0_IRQHandler(void)
{
    interrupt_flag = 1;

    LPC_SC->EXTINT = (1<<0);
}

