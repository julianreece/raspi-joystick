
#ifndef UART_H
#define UART_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pico/stdlib.h"
#include "hardware/uart.h"

#define BAUD_RATE 115200
#define UART_ID uart0
#define UART_PIN_TX 0
#define UART_PIN_RX 1

void uart_initialize();

size_t uart_printf(const char* format, ...);

#endif
