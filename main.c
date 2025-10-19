
#include <stdio.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"

#include "uart.h"
#include "ht16k33.h"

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

    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_PIN_TX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_TX));
    gpio_set_function(UART_PIN_RX, UART_FUNCSEL_NUM(UART_ID, UART_PIN_RX));

#if !defined(i2c_default) || !defined(PICO_DEFAULT_I2C_SDA_PIN) || !defined(PICO_DEFAULT_I2C_SCL_PIN)
    uart_printf("i2c_default not defined\n");
#endif

    adc_init();
    adc_gpio_init(ADC0_GPIO);
    adc_gpio_init(ADC1_GPIO);

    i2c_init(i2c_default, 100 * 1000);

    gpio_set_function(LED_DISPLAY_SDA, GPIO_FUNC_I2C);
    gpio_set_function(LED_DISPLAY_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(LED_DISPLAY_SDA);
    gpio_pull_up(LED_DISPLAY_SCL);

    bi_decl(bi_2pins_with_func(PICO_DEFAULT_I2C_SDA_PIN, PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C));

    ht16k33_init();

    ht16k33_display_set(0, 0);
    ht16k33_display_set(1, 0);
    ht16k33_display_set(2, 0);
    ht16k33_display_set(3, 0);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_put(LED_PIN, 1);

    ht16k33_display_set(0, 9);
    ht16k33_display_set(1, 9);
    ht16k33_display_set(2, 9);
    ht16k33_display_set(3, 9);

    sleep_ms(2500);

    const uint adc_max = (1 << 12) - 1;
    const float conv = 3.3f / (1 << 12);

    const uint bar_width = 40;

    const uint16_t start_int = 9999;
    uint32_t bytes_leaked = 0;
    uint16_t i = start_int;

    while (1) {

        /*
        adc_select_input(ADC0);
        uint16_t adc_x_raw = adc_read();
        adc_select_input(ADC1);
        uint16_t adc_y_raw = adc_read();
        float adcx = (float) adc_x_raw * conv;
        float adcy = (float) adc_y_raw * conv;

        uart_printf("%f %f %u-%u\n", adcx, adcy, adc_x_raw, adc_y_raw);
        */

        char* remaining = malloc(4 * sizeof(char));
        // no error checking ......
        

        if (i > start_int) {
            i = start_int;
        }

        snprintf(remaining, 4, "%d", (int) i);

        ht16k33_display_string(remaining);

        free(remaining);

        i--;
        uart_printf("%d\n", i);

        sleep_ms(20);
    }

    return 0;
}
