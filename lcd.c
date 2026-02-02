#include <util/delay.h>
#include "lcd.h"
#include "i2c.h"

#define LCD_ADDR (0x27 << 1)

#define LCD_RS  0x01
#define LCD_EN  0x04
#define LCD_BL  0x08

static uint8_t backlight = LCD_BL;

static void lcd_write(uint8_t data) {
    i2c_start(LCD_ADDR);
    i2c_write(data | backlight);
    i2c_stop();
}

void lcd_backlight_on(void) {
    backlight = LCD_BL;
    lcd_write(0);   // force update to PCF8574
}

void lcd_backlight_off(void) {
    backlight = 0;
    lcd_write(0);   // force update
}

static void lcd_pulse(uint8_t data) {
    lcd_write(data | LCD_EN);
    _delay_us(1);
    lcd_write(data & ~LCD_EN);
    _delay_us(50);
}

static void lcd_send_nibble(uint8_t nibble, uint8_t rs) {
    lcd_pulse((nibble << 4) | rs);
}

void lcd_cmd(uint8_t cmd) {
    lcd_send_nibble(cmd >> 4, 0);
    lcd_send_nibble(cmd & 0x0F, 0);
}

void lcd_data(uint8_t data) {
    lcd_send_nibble(data >> 4, LCD_RS);
    lcd_send_nibble(data & 0x0F, LCD_RS);
}

void lcd_init(void) {
    _delay_ms(50);
    lcd_send_nibble(0x03, 0);
    _delay_ms(5);
    lcd_send_nibble(0x03, 0);
    _delay_us(150);
    lcd_send_nibble(0x02, 0);

    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    _delay_ms(2);
}

void lcd_clear(void) {
    lcd_cmd(0x01);
    _delay_ms(2);
}

void lcd_gotoxy(uint8_t x, uint8_t y) {
    static const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    lcd_cmd(0x80 | (x + row_offsets[y]));
}

void lcd_print(const char *s) {
    while (*s) lcd_data(*s++);
}
