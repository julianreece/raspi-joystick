
#include "uart.h"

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
