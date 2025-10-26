
#include "ht16k33.h"

uint16_t char_to_pattern(char c) {

    /*
    int16_t alpha[] = {
        0xF7,0x128F,0x39,0x120F,0xF9,0xF1,0xBD,0xF6,0x1209,0x1E,0x2470,0x38,0x536,0x2136,
        0x3F,0xF3,0x203F,0x20F3,0x18D,0x1201,0x3E,0xC30,0x2836,0x2D00,0x1500,0xC09
    };

    int16_t num[] = {
        0xC3F,0x406,0xDB,0x8F,0xE6,0xED,0xFD,0x1401,0xFF,0xE7
    };
    */

    uint8_t char_map[] = {
        0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f
    };

    /*
    if (isalpha(c)) {
        return alpha[toupper(c) - 'A'];
    }

    if (isdigit(c)) {
        return num[c - '0'];
    }
    */

    return char_map[c - '0'];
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

void ht16k33_display_set(int position, uint16_t bin) {

    uint8_t buf[3];
    buf[0] = position * 2;
    buf[1] = bin & 0xff;
    buf[2] = bin >> 8;
#ifdef i2c_default
    i2c_write_blocking(i2c_default, I2C_ADDR, buf, count_of(buf), false);
#endif
}

void ht16k33_display_char(int position, char c) {
    ht16k33_display_set(position, char_to_pattern(c));
}

void ht16k33_display_string(char* str) {
    int digit = 0;

    while (*str && digit <= NUM_DIGITS) {
        if (digit == 2) { // digit #2 is the colon
            digit++;
            continue;
        }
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

void ht16k33_display_number(int16_t num) {

	uint16_t num_abs = abs(num);

    if (num_abs > 9999) {
        ht16k33_display_error(DISP_ERR_OUT_OF_RANGE);
        return;
    }

    char* string = malloc(5 * sizeof(char));
    if (string == NULL) {
    	uart_printf("ht16k33_display_number string malloc failed\n");
        return;
    }

    snprintf(string, 5, "%.4d", num_abs); // fill leading zeroes

    ht16k33_display_string(string);

    free(string);
}

int ht16k33_display_error(uint8_t err_code) {

	char* string = malloc(5 * sizeof(char));
	if (string == NULL) {
		return -1;
	}

    ht16k33_display_set(0, E);
    ht16k33_display_set(1, R);
    ht16k33_display_set(2, 0x00);
    ht16k33_display_set(3, R);
    ht16k33_display_set(4, char_to_pattern(err_code));
}

void ht16k33_zero_out() {

	ht16k33_display_set(0, 0x00);
    ht16k33_display_set(1, 0x00);
    ht16k33_display_set(2, 0x00);
    ht16k33_display_set(3, 0x00);
    ht16k33_display_set(4, 0x00);
}
