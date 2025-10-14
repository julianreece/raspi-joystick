
#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/uart.h"
#include "hardware/adc.h"

#include "uart.h"

#define LED_PIN 25

#define JOYSTICK_X_PIN 26
#define JOYSTICK_Y_PIN 27

// ADC inputs 0-3 are GPIO 26-29; 4 is temp
#define ADC0 0
#define ADC1 1
#define ADC2 2
#define ADC_TEMP 3

int main() {
    
    stdio_init_all();
    adc_init();

    adc_gpio_init(JOYSTICK_X_PIN);
    adc_gpio_init(JOYSTICK_Y_PIN);

    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_PIN_TX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_TX));
    gpio_set_function(UART_PIN_RX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_RX));

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    const uint adc_max = (1 << 12) - 1;
    const float conv = 3.3f / ( 1 << 12);    

    while (1) {
        /*
        adc_select_input(ADC0);
        uint adc_x_raw = adc_read();
        adc_select_input(ADC1);
        uint adc_y_raw = adc_read();
        */

        adc_select_input(ADC0);
        const uint selected_input = adc_get_selected_input();
        uint16_t adc_raw = adc_read();

        //uart_printf("x: %d/%d y: %d/%d\r\n", adc_x_raw, adc_max, adc_y_raw, adc_max);
        uart_printf("pot: 0x%x/0x%x (%u)\n", adc_raw, adc_max, selected_input);

        sleep_ms(100);
    }

    return 0;
}

