#include "lcd_wrapper.h"
#include "bigNumbers.h"
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void lcd_init() {
  lcd.init();
  lcd.backlight();
  lcd_create_number();
}

void lcd_clear() { lcd.clear(); }

void lcd_set_cursor(int y, int x) { lcd.setCursor(x, y); }
void lcd_print(char *text) { lcd.print(text); }
void lcd_print_char(char text) { lcd.write(text); }

void lcd_print_at(int y, int x, char *text) {
  lcd_set_cursor(y, x);
  lcd_print(text);
}

void lcd_backlight(bool state) {
  if (state == true) {
    lcd.backlight();
  } else {
    lcd.noBacklight();
  }
}

void lcd_create_number() {
  byte up[8] = {B11111, B11111, B00000, B00000, B00000, B00000, B00000, B00000};
  byte down[8] = {B00000, B00000, B00000, B00000,
                  B00000, B00000, B11111, B11111};
  byte left[8] = {B11111, B11111, B11000, B11000,
                  B11000, B11000, B11111, B11111};
  byte right[8] = {B11111, B11111, B00011, B00011,
                   B00011, B00011, B11111, B11111};
  byte right_up[8] = {B11111, B11111, B00011, B00011,
                      B00011, B00011, B00011, B00011};
  byte left_up[8] = {B11111, B11111, B11000, B11000,
                     B11000, B11000, B11000, B11000};
  byte right_down[8] = {B00011, B00011, B00011, B00011,
                        B00011, B00011, B11111, B11111};
  byte left_down[8] = {B11000, B11000, B11000, B11000,
                       B11000, B11000, B11111, B11111};
  lcd.createChar(0, down);
  lcd.createChar(1, up);
  lcd.createChar(2, left);
  lcd.createChar(3, right);
  lcd.createChar(4, left_down);
  lcd.createChar(5, right_down);
  lcd.createChar(6, left_up);
  lcd.createChar(7, right_up);
}
void print_0(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(6);
  lcd_set_cursor(0, pos + 1);
  lcd.write(7);
  lcd_set_cursor(1, pos);
  lcd.write(4);
  lcd_set_cursor(1, pos + 1);
  lcd.write(5);
}
void print_1(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(7);
  lcd_set_cursor(0, pos + 1);
  lcd.print(" ");
  lcd_set_cursor(1, pos);
  lcd.write(5);
  lcd_set_cursor(1, pos + 1);
  lcd.write(0);
}
void print_2(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(1);
  lcd_set_cursor(0, pos + 1);
  lcd.write(3);
  lcd_set_cursor(1, pos);
  lcd.write(2);
  lcd_set_cursor(1, pos + 1);
  lcd.write(0);
}
void print_3(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(1);
  lcd_set_cursor(0, pos + 1);
  lcd.write(3);
  lcd_set_cursor(1, pos);
  lcd.write(0);
  lcd_set_cursor(1, pos + 1);
  lcd.write(3);
}
void print_4(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(4);
  lcd_set_cursor(0, pos + 1);
  lcd.write(5);
  lcd_set_cursor(1, pos);
  lcd.print(" ");
  lcd_set_cursor(1, pos + 1);
  lcd.write(7);
}
void print_5(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(2);
  lcd_set_cursor(0, pos + 1);
  lcd.write(1);
  lcd_set_cursor(1, pos);
  lcd.write(0);
  lcd_set_cursor(1, pos + 1);
  lcd.write(3);
}
void print_6(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(6);
  lcd_set_cursor(0, pos + 1);
  lcd.write(1);
  lcd_set_cursor(1, pos);
  lcd.write(2);
  lcd_set_cursor(1, pos + 1);
  lcd.write(3);
}
void print_7(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(1);
  lcd_set_cursor(0, pos + 1);
  lcd.write(7);
  lcd_set_cursor(1, pos);
  lcd.print(" ");
  lcd_set_cursor(1, pos + 1);
  lcd.write(7);
}
void print_8(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(2);
  lcd_set_cursor(0, pos + 1);
  lcd.write(3);
  lcd_set_cursor(1, pos);
  lcd.write(2);
  lcd_set_cursor(1, pos + 1);
  lcd.write(3);
}
void print_9(int pos) {
  lcd_set_cursor(0, pos);
  lcd.write(2);
  lcd_set_cursor(0, pos + 1);
  lcd.write(3);
  lcd_set_cursor(1, pos);
  lcd.write(0);
  lcd_set_cursor(1, pos + 1);
  lcd.write(5);
}
void print_number(int num, int pos) {
  switch (num) {
  case 0:
    print_0(pos);
    break;
  case 1:
    print_1(pos);
    break;
  case 2:
    print_2(pos);
    break;
  case 3:
    print_3(pos);
    break;
  case 4:
    print_4(pos);
    break;
  case 5:
    print_5(pos);
    break;
  case 6:
    print_6(pos);
    break;
  case 7:
    print_7(pos);
    break;
  case 8:
    print_8(pos);
    break;
  case 9:
    print_9(pos);
    break;
  default:
    break;
  }
}