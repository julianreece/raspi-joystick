
#include <stdio.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"
#include "pico/binary_info.h"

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

#define LED_DISPLAY_SDA PICO_DEFAULT_I2C_SDA_PIN
#define LED_DISPLAY_SCL PICO_DEFAULT_I2C_SCL_PIN

#define NUM_DIGITS 4
#define I2C_ADDR 0x70

#define HT16K33_SYSTEM_STANDBY  0x20
#define HT16K33_SYSTEM_RUN      0x21
#define HT16K33_SET_ROW_INT     0xA0 // 160
#define HT16K33_BRIGHTNESS      0xE0 // 224
#define HT16K33_DISPLAY_SETUP   0x80

#define HT16K33_DISPLAY_OFF     0x0
#define HT16K33_DISPLAY_ON      0x1
#define HT16K33_BLINK_2HZ       0x2
#define HT16K33_BLINK_1HZ       0x4
#define HT16K33_BLINK_0p5HZ     0x6

uint16_t char_to_pattern(char c) {
    int16_t alpha[] = {
        0xF7,0x128F,0x39,0x120F,0xF9,0xF1,0xBD,0xF6,0x1209,0x1E,0x2470,0x38,0x536,0x2136,
        0x3F,0xF3,0x203F,0x20F3,0x18D,0x1201,0x3E,0xC30,0x2836,0x2D00,0x1500,0xC09
    };

    int16_t num[] = {
        0xC3F,0x406,0xDB,0x8F,0xE6,0xED,0xFD,0x1401,0xFF,0xE7
    };

    if (isalpha(c)) {
        return alpha[toupper(c) - 'A'];
    }

    if (isdigit(c)) {
        return num[c - '0'];
    }

    return 0;
}

void i2c_write_byte(uint8_t val) {
#ifdef i2c_default
    i2c_write_blocking(i2c_default, I2C_ADDR, &val, 1, false);
#endif
}

void ht16k33_init() {
    i2c_write_byte(HT16K33_SYSTEM_RUN);
    i2c_write_byte(HT16K33_SET_ROW_INT);
    i2c_write_byte(HT16K33_DISPLAY_SETUP | HT16K33_DISPLAY_ON);
}

static inline void ht16k33_display_set(int position, uint16_t bin) {
    uint8_t buf[3];
    buf[0] = position * 2;
    buf[1] = bin & 0xff;
    buf[2] = bin >> 8;
#ifdef i2c_default
    i2c_write_blocking(i2c_default, I2C_ADDR, buf, count_of(buf), false);
#endif
}

static inline void ht16k33_display_char(int position, char c) {
    ht16k33_display_set(position, char_to_pattern(c));
}

void ht16k33_display_string(char* str) {
    int digit = 0;

    while (*str && digit <= NUM_DIGITS) {
        ht16k33_display_char(digit++, *str++);
    }
}

void ht16k33_scroll_string(char* str, uint8_t interval) {
    int l = strlen(str);

    if (l < NUM_DIGITS) {
        ht16k33_display_string(str);
    } else {
        for (int i=0; i<l-NUM_DIGITS+1; i++) {
            ht16k33_display_string(&str[i]);
            sleep_ms(interval);
        }
    }
}

void ht16k33_set_brightness(int brightness) {
    i2c_write_byte(HT16K33_BRIGHTNESS | (brightness <= 15 ? brightness : 15));
}

void ht16k33_set_blink(int blink) {
    int s = 0;

    switch (blink) {
        case 1: s = HT16K33_BLINK_2HZ; break;
        case 2: s = HT16K33_BLINK_1HZ; break;
        case 3: s = HT16K33_BLINK_0p5HZ; break;
        default: break;
    }

    i2c_write_byte(HT16K33_DISPLAY_SETUP | HT16K33_DISPLAY_ON | s);
}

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
