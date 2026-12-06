# LPC1768 Alert System With GSM

## Description

This project is an embedded-based appliance control and alert system developed using the LPC1768 ARM Cortex-M3 microcontroller and Embedded C.

The system uses GPIO for controlling a fan, two lights and a buzzer. A 16x2 LCD displays the appliance status, while an external interrupt (EINT0) provides manual override functionality.

A GSM module is integrated through UART communication to send SMS notifications when the manual override is activated.

## Features

- Fan ON/OFF control using GPIO
- Independent control of two lights
- 16x2 LCD status monitoring
- Buzzer control
- External interrupt (EINT0) based manual override
- GSM-based SMS alert notification
- UART communication between LPC1768 and GSM module
- All outputs turned OFF during manual override

## Hardware Requirements

- LPC1768 ARM Cortex-M3 Development Board
- GSM Module (SIM800L / SIM900A, depending on implementation)
- 16x2 LCD Display
- DC Motor / Fan
- LEDs
- Buzzer
- Push Button
- Connecting Wires
- Suitable external power supply for GSM module

## Software Requirements

- Keil uVision 4
- Embedded C
- LPC1768 CMSIS Library

## Communication Protocols

- UART – GSM module communication
- GPIO – Appliance control
- External Interrupt – Manual override

## Working Principle

1. The LPC1768 initializes GPIO, LCD, UART and external interrupt configurations.
2. The fan and two lights are controlled through GPIO pins.
3. The LCD displays the current system status.
4. When the external interrupt is triggered, the system activates manual override.
5. The fan, lights and buzzer are turned OFF.
6. The GSM module sends an SMS alert to the configured mobile number.
7. The LCD displays the manual override status.

## Project Structure

```text
LPC1768-Alert-System-With-GSM/
│
├── main.c
├── gsm.c
├── gsm.h
├── uart.h
├── lcd.h
├── interrupt.c
├── interrupt.h
└── README.md
```

## Applications

- Embedded home automation
- Remote alert notification systems
- Appliance control systems
- Interrupt-based embedded applications
- GSM-based monitoring systems

## Author

Gopi

Electronics and Communication Engineering

Embedded Systems | Embedded C | ARM Cortex-M3 (LPC1768)

---

**Note:** This version extends the LPC1768 Alert System by integrating GSM communication for SMS-based alert notifications.
