#include <lpc17xx.h>
#include "gsm.h"
#include "uart.h"
#include "lcd.h"

void GSM_Init(void)
{
    /* Check GSM communication */
    UART_str_send((unsigned char *)"AT\r\n");
    delay(1000);

    /* Set SMS text mode */
    UART_str_send((unsigned char *)"AT+CMGF=1\r\n");
    delay(1000);
}

void GSM_SendSMS(unsigned char *number,
                 unsigned char *message)
{
    /* Set SMS text mode */
    UART_str_send((unsigned char *)"AT+CMGF=1\r\n");
    delay(1000);

    /* Enter mobile number */
    UART_str_send((unsigned char *)"AT+CMGS=\"");
    UART_str_send(number);
    UART_str_send((unsigned char *)"\"\r\n");

    delay(2000);

    /* Send message */
    UART_str_send(message);

    /* Ctrl+Z to send SMS */
    UART_Data_Send(26);

    delay(5000);
}

void GSM_SendAlert(void)
{
    unsigned char number[] = "+91XXXXXXXXXX";

    unsigned char message[] =
        "ALERT! Manual Override Activated. "
        "Fan OFF, Light1 OFF, Light2 OFF.";

    GSM_SendSMS(number, message);
}
