#include "lcd_wrapper.h"

void lcd_init();

void lcd_clear();

void lcd_set_cursor(int y, int x);

void lcd_print(char* text);

void lcd_print_at(int y, int x, char* text);

void lcd_backlight(bool state);
