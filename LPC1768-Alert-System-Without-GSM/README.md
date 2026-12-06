# LPC1768 Alert System Without GSM

## Description
This project is an embedded-based appliance control and alert system developed using the LPC1768 ARM Cortex-M3 microcontroller and Embedded C. It provides fan and light control, LCD status monitoring, buzzer alerts, and manual override functionality using external interrupts.

## Features
- Fan ON/OFF control
- Two independent light controls
- 16x2 LCD status display
- Buzzer control
- External interrupt (EINT0)
- Manual override to turn OFF all outputs

## Hardware Requirements
- LPC1768 Development Board
- 16x2 LCD Display
- DC Motor / Fan
- LEDs
- Buzzer
- Push Button

## Software Requirements
- Keil uVision 4
- Embedded C
- LPC1768 CMSIS Library

## Working
The LPC1768 controls the fan and two lights through GPIO pins. The LCD displays the system status. When the external interrupt push button is pressed, the system turns OFF all outputs and updates the LCD with the manual override message.

## Author
Gopi

Electronics and Communication Engineering
