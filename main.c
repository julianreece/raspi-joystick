
#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"

#include "uart.h"

#define LED_PIN 25 

#define ADC0_GPIO 26
#define ADC1_GPIO 27
#define ADC2_GPIO 28

// ADC inputs 0-3 are GPIO 26-29; 4 is temp
#define ADC0 0
#define ADC1 1
#define ADC2 2
#define ADC_TEMP 3

int main() {
    
    stdio_init_all();

    adc_init();
    adc_gpio_init(26);
    adc_gpio_init(27);
    

    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_PIN_TX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_TX));
    gpio_set_function(UART_PIN_RX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_RX));

    uart_printf("uart init\n");

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_put(LED_PIN, 1);

    const uint adc_max = (1 << 12) - 1;
    const float conv = 3.3f / (1 << 12);

    while (1) {
        adc_select_input(0);
        uint16_t adc_x_raw = adc_read();
        adc_select_input(1);
        uint16_t adc_y_raw = adc_read();
        float adcx = (float) adc_x_raw * conv;
        float adcy = (float) adc_y_raw * conv;
        //uart_printf("%u\n", adc);

        //uart_printf("selected adc: %d\n", adc_get_selected_input());
        
        uart_printf("%f %f %u-%u\n", adcx, adcy, adc_x_raw, adc_y_raw);



        /*
        adc_select_input(0);
        uint selected_input = adc_get_selected_input();
        uint16_t adc_raw0 = adc_read();
        adc_select_input(1);
        selected_input = adc_get_selected_input();
        uint16_t adc_raw1 = adc_read();
        */

       
        /*
        uint16_t adc_raw = adc_read();
        double adc = (float) adc_raw * conv;

        uart_printf("%f (raw: %u, conv: %f)\n", adc, adc_raw, conv);
        */

        sleep_ms(500);
    }

    return 0;
}

