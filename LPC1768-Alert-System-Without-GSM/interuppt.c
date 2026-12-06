
#include <lpc17xx.h>
#include "intreruppt.h"

void extint0_config(void)
{
    LPC_PINCON->PINSEL4 &= ~(3<<20);
    LPC_PINCON->PINSEL4 |=  (1<<20);  // P2.10 as EINT0

    LPC_PINCON->PINMODE4 &= ~(3<<20); // Internal pull-up

    LPC_SC->EXTMODE |= (1<<0);        // Edge triggering
    LPC_SC->EXTPOLAR &= ~(1<<0);      // Falling edge

    LPC_SC->EXTINT = (1<<0);          // Clear pending interrupt

    NVIC_SetPriority(EINT0_IRQn, 2);
    NVIC_EnableIRQ(EINT0_IRQn);
}

void EINT0_IRQHandler(void)
{
    LPC_SC->EXTINT = (1<<0);          // Clear interrupt
}
