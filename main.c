
#include <stdio.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"

#include "uart.h"
#include "ht16k33.h"

#define LED_PIN 25
#define BUTTON_PIN 10

#define ADC0_GPIO 26
#define ADC1_GPIO 27
#define ADC2_GPIO 28
#define ADC3_GPIO 29

// ADC inputs 0-3 are GPIO 26-29; 4 is temp
#define ADC0 0
#define ADC1 1
#define ADC2 2
#define ADC_TEMP 3

enum DisplaySelection {
	DISP_SEL1,
	DISP_SEL2,
	DISP_SEL3,
	DISP_SEL4
};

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
    i2c_init(i2c1, 100 * 1000);

    gpio_set_function(LED_DISPLAY_SDA, GPIO_FUNC_I2C);
    gpio_set_function(LED_DISPLAY_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(LED_DISPLAY_SDA);
    gpio_pull_up(LED_DISPLAY_SCL);

    bi_decl(bi_2pins_with_func(PICO_DEFAULT_I2C_SDA_PIN, PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C));

    ht16k33_init();

    ht16k33_display_set(0, 0x00);
    ht16k33_display_set(1, 0x00);
    ht16k33_display_set(2, 0x00);
    ht16k33_display_set(3, 0x00);
    ht16k33_display_set(4, 0x00);

    uart_printf("\n\n\nstart");

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_put(LED_PIN, 1);

    adc_gpio_init(ADC2_GPIO);

    gpio_init(BUTTON_PIN);
    gpio_set_function(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    adc_set_temp_sensor_enabled(true);
    adc_gpio_init(ADC3_GPIO);

    /*
    gpio_set_function(19, GPIO_FUNC_I2C);
    gpio_set_function(18, GPIO_FUNC_I2C);
    gpio_pull_up(19);
    gpio_pull_up(18);

    bi_decl(bi_2pins_with_func(18, 19, GPIO_FUNC_I2C));
    */

    const uint adc_max = (1 << 12) - 1;
    const float conv = 3.3f / (1 << 12);

    const uint bar_width = 40;

    char* str1 = "9999";
    char* str2 = "0000";

    uint8_t display_selection = DISP_SEL1;

    uint16_t i = 0;

    uint16_t adc_x_total = 0;
    uint16_t adc_y_total = 0;

    uint16_t adc_2_total = 0;

    const int sample_rate = 10;

    while (1) {

	    adc_select_input(ADC0);
        uint16_t adc_x_raw = adc_read();
        adc_select_input(ADC1);
        uint16_t adc_y_raw = adc_read();
        float adcx = (float) adc_x_raw * conv;
        float adcy = (float) adc_y_raw * conv;

        adc_x_total += adc_x_raw;
        adc_y_total += adc_y_raw;

        adc_select_input(ADC2);
        uint16_t adc_pot_raw = adc_read();

        adc_2_total += adc_pot_raw;

        if (i % sample_rate == 0) {

            //ht16k33_display_number(button1_selection ? 1234 : -1);

            int adc_x_sample = adc_x_total / sample_rate;
            int adc_y_sample = adc_y_total / sample_rate;

            int adc_2_sample = adc_2_total / sample_rate;

            int brightness = adc_2_sample >> 8;
            ht16k33_set_brightness(brightness);
            uart_printf("brightness: %d\n", brightness);

            //uart_printf("new brightness: %d %d (%d)\n", brightness, adc_2_sample, adc_pot_raw);

            uart_printf("%d (%d - %fv) %d (%d - %fv)\n", adc_x_sample, adc_x_raw, adcx, adc_y_sample, adc_y_raw, adcy);

            int samp_diff = adc_x_sample - adc_y_sample;

            switch (display_selection) {
	           	case DISP_SEL1:
					ht16k33_display_number(1234);
					break;
	           	case DISP_SEL2:
					ht16k33_display_number(5678);
					break;
	           	case DISP_SEL3:
					ht16k33_display_number(10000); // force error
					break;
	           	case DISP_SEL4:
					ht16k33_display_number(samp_diff);
					break;
				default:
					ht16k33_display_error(DISP_ERR_NOSEL);
            }

            /*
            uint8_t dst;
            int knob_reading = i2c_read_blocking(i2c1, 0x3A, &dst, 2, true);

            if (knob_reading == PICO_ERROR_GENERIC) {
               	uart_printf("could not read knob (%d)\n", knob_reading);
            } else {
               	uart_printf("%d 0x%02x (read %d bytes)\n", dst, dst, knob_reading);
                ht16k33_display_number(dst);
            }
            */
            /*
            adc_select_input(4);// 3?? 4/?? idk
            float adc_3_raw = (float) adc_read() * conv;
            float tmp = 27.0f - (adc_3_raw - 0.706f) / 0.001721f;
            uart_printf("%f %f %fc\n", conv, adc_3_raw, tmp);
            */

            adc_x_total = adc_y_total = adc_2_total = 0; // reset sample totals

            i = 0;
        }

        // uart_printf("%f %f %u-%u\n", adcx, adcy, adc_x_raw, adc_y_raw);

        if (gpio_get(BUTTON_PIN) == 0) {
            //uart_printf("button pressed\n");
            while (gpio_get(BUTTON_PIN) == 0) {
                ; // TODO: fix pausing entire program when held
            }

            display_selection++;
            if (display_selection > DISP_SEL4) {
            	display_selection = DISP_SEL1;
            }
            // increment selection value instead of flip for more than 2 options
        }

        i++;
        sleep_ms(5);
    }

    return 0;
}
