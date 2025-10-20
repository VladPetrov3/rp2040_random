#pragma once
#include "pico/stdlib.h"

#define HAL_UART_ID uart0
#define HAL_UART_BAUDRATE 115200
#define HAL_UART_TX_PIN 0
#define HAL_UART_RX_PIN 1

#define BOARD_LED_PIN 25

void board_init(void);


