#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_cmd(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_clear(void);
void lcd_gotoxy(uint8_t x, uint8_t y);
void lcd_print(const char *s);
void lcd_backlight_on(void);
void lcd_backlight_off(void);


#endif
