
#include "uart.h"

void uart_initialize() {
		
	uart_init(UART_ID, BAUD_RATE);
	gpio_set_function(UART_PIN_TX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_TX));
	gpio_set_function(UART_PIN_RX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_RX));
	
	uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE);

	uart_printf("uart initalized\n");
	uart_printf("hello world\n");
}

size_t uart_printf(const char* format, ...) {
    
    va_list(args);
    va_start(args, format);

    char* output = malloc(1024 * sizeof(char));
    if (output == NULL) { return 1; }

    size_t size = vsnprintf(output, 1024, format, args);
    strlcat(output, "\r", 1024);

    uart_puts(UART_ID, output);

    free(output);

    va_end(args);

    return size;
}
