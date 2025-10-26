
#ifndef HT16K33_H
#define HT16K33_H

#include <stdlib.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "pico/binary_info.h"

#include "uart.h"

#define LED_DISPLAY_SDA PICO_DEFAULT_I2C_SDA_PIN
#define LED_DISPLAY_SCL PICO_DEFAULT_I2C_SCL_PIN

#define NUM_DIGITS 4
#define I2C_ADDR 0x70 // address of ht16k33 board

#define HT16K33_SYSTEM_STANDBY  0x20
#define HT16K33_SYSTEM_RUN      0x21
#define HT16K33_SET_ROW_INT     0xA0
#define HT16K33_BRIGHTNESS      0xE0
#define HT16K33_DISPLAY_SETUP   0x80

#define HT16K33_DISPLAY_OFF     0x0
#define HT16K33_DISPLAY_ON      0x1
#define HT16K33_BLINK_2HZ       0x2
#define HT16K33_BLINK_1HZ       0x4
#define HT16K33_BLINK_0p5HZ     0x6

#define NEGATIVE 0x40
#define E 0x79 // uppercase 'E'
#define R 0x50 // lowercase 'r'

#define DISP_ERR_OUT_OF_RANGE 1
#define DISP_ERR_NOSEL 2

uint16_t char_to_pattern(char c);
void i2c_write_byte(uint8_t val);
void ht16k33_init();
void ht16k33_display_set(int position, uint16_t bin);
void ht16k33_display_char(int position, char c);
void ht16k33_display_string(char* str);
void ht16k33_scroll_string(char* str, uint8_t interval);
void ht16k33_set_brightness(int brightness);
void ht16k33_set_blink(int blink);
void ht16k33_display_number(int16_t num);
int ht16k33_display_error(uint8_t err_code);
void ht16k33_zero_out();

#endif /* HT16K33_H */
