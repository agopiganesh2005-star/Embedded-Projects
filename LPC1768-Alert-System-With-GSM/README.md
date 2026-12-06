# LPC1768 Alert System With GSM

## Project Description

This project is an embedded-based appliance alert system developed using the **LPC1768 ARM Cortex-M3 microcontroller** and Embedded C.

The system uses an external interrupt to activate a manual override. When the interrupt is triggered, the system switches OFF the fan, lights and buzzer, updates the LCD display and sends an SMS alert to a predefined mobile number through a GSM module using UART communication.

## Features

- LPC1768 ARM Cortex-M3 microcontroller
- Fan and light control using GPIO
- LCD display for system status monitoring
- External interrupt (EINT0) for manual override
- Buzzer control
- GSM-based SMS alert notification
- UART communication between LPC1768 and GSM module

## Hardware Requirements

- LPC1768 Development Board
- GSM Module (SIM800L / SIM900A, depending on hardware used)
- 16x2 LCD Display
- DC Motor / Fan
- LEDs
- Buzzer
- Push Button
- Suitable power supply

## Software Requirements

- Keil µVision 4
- Embedded C
- LPC1768 CMSIS / Device Support
- Flash Magic (for programming the microcontroller)

## Communication Protocols

| Communication | Purpose |
|---|---|
| UART | Communication between LPC1768 and GSM module |
| GPIO | Fan, LED and buzzer control |
| External Interrupt | Manual override activation |

## Working Principle

1. The LPC1768 initializes the system clock, GPIO, LCD, UART and external interrupt.
2. The LCD displays the initial appliance status.
3. When the external interrupt (EINT0) is triggered, the interrupt flag is set.
4. The main program detects the interrupt flag.
5. The fan, lights and buzzer are switched OFF.
6. The LCD displays **MANUAL OVERRIDE – ALL OUTPUTS OFF**.
7. The GSM module sends an SMS alert to the predefined mobile number.
8. The interrupt flag is reset.

## Project Folder Structure

```text
LPC1768-Alert-System-With-GSM/
│
├── README.md
├── main.c
├── interrupt.c
├── intreruppt.h
├── lcd.h
├── uart.c
├── uart.h
└── gsm.h
```

Note: GSM functions are currently integrated directly into `main.c`. The separate `gsm.h` file is optional and is not required by this implementation.

## Author

**Gopi**

Electronics and Communication Engineering (ECE)

## Project Status

GSM integration code added. Hardware testing and SMS delivery verification are pending.
