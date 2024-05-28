#include "states.h"
#include "bigNumbers.h"
#include "config.h"
#include "lcd_wrapper.h"
#include "rtc_wrapper.h"
#include <Arduino.h>
#include"alarm.h"
#include"sensors.h"

enum state state_clock(int *hour, int *minutes) {
  int btn = 0, btn_old = 1;
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return SHOW_DATE;
    }
    btn_old = btn;
    lcd_set_cursor(0, 5);
    lcd_print_char((char)165);
    lcd_set_cursor(1, 5);
    lcd_print_char((char)165);

    print_number(static_cast<int>(get_hours()) / 10, 0);
    print_number(static_cast<int>(get_hours()) % 10, 3);

    lcd_set_cursor(0, 11);
    lcd_print_char((char)165);
    lcd_set_cursor(1, 11);
    lcd_print_char((char)165);

    print_number(static_cast<int>(get_minutes()) / 10, 6);
    print_number(static_cast<int>(get_minutes()) % 10, 9);

    print_number(static_cast<int>(get_seconds()) / 10, 12);
    print_number(static_cast<int>(get_seconds()) % 10, 14);
  }
}

enum state state_alarm(int *hour, int *minutes) {
  int btn = 0, btn_old = 1;
  int btn1 = 0, btn_old1 = 1;
  int btn2 = 0, btn_old2 = 1;
  lcd_set_cursor(0, 0);
  lcd_print("alarm:");
  print_number(*hour / 10, 6);
  print_number(*hour % 10, 8);
  lcd_set_cursor(0, 10);
  lcd_print_char((char)165);
  lcd_set_cursor(1, 10);
  lcd_print_char((char)165);
  print_number(*minutes / 10, 11);
  print_number(*minutes % 10, 14);
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    btn1 = !digitalRead(BTN2_PIN);
    btn2 = !digitalRead(BTN3_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return TIMER;
    }
    if (!btn_old1 && btn1) {
      if (*hour == 23) {
        (*hour) = 0;
      } else {
        (*hour)++;
      }
      lcd_set_cursor(0, 0);
      lcd_print("alarm:");
      print_number(*hour / 10, 6);
      print_number(*hour % 10, 8);
      lcd_set_cursor(0, 10);
      lcd_print_char((char)165);
      lcd_set_cursor(1, 10);
      lcd_print_char((char)165);
      print_number(*minutes / 10, 11);
      print_number(*minutes % 10, 14);
    }
    if (!btn_old2 && btn2) {
      if (*minutes == 59) {
        *minutes = 0;
      } else {
        (*minutes)++;
      }
      lcd_set_cursor(0, 0);
      lcd_print("alarm:");
      print_number(*hour / 10, 6);
      print_number(*hour % 10, 8);
      lcd_set_cursor(0, 10);
      lcd_print_char((char)165);
      lcd_set_cursor(1, 10);
      lcd_print_char((char)165);
      print_number(*minutes / 10, 11);
      print_number(*minutes % 10, 14);
    }
    btn_old = btn;
    btn_old1 = btn1;
    btn_old2 = btn2;
  }
}

enum state state_show_date(int *hour, int *minutes) {
  int btn = 0, btn_old = 1;
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return SHOW_ENV;
    }
    btn_old = btn;
    int year = get_year();
    byte month = get_month();
    byte day = get_day();
    lcd_set_cursor(0, 0);
    lcd_print("Date: ");
    char buffer[11];
    sprintf(buffer, "%02u.%02u.%d", day, month, year);
    lcd_print(buffer);
  }
}

enum state state_show_env(int *hour, int *minutes) {
  int btn = 0, btn_old = 1;
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return ALARM;
    }
    btn_old = btn;

    int temperature = (int)get_temperature();
    int humidity = get_humidity();
    print_number(temperature / 10, 1);
    print_number(temperature % 10, 4);

    print_number(humidity / 10, 8);
    print_number(humidity % 10, 11);

    lcd_set_cursor(0, 6);
    lcd_print_char((char)223);//hradus
    lcd_set_cursor(1, 7);
    lcd_print_char((char)44);//,
    lcd_set_cursor(1, 14);
    lcd_print_char((char)37);//.
  }
}

enum state state_factory_reset(int *hour, int *minutes) {
  lcd_set_cursor(0, 0);
  lcd_print("for reset press");
  lcd_set_cursor(1, 0);
  lcd_print("button 2");
  int btn = 0, btn_old = 1, btn1 = 0, btn_old1 = 1;
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    btn1 = !digitalRead(BTN2_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return CLOCK;
    }
    if (!btn_old1 && btn1) {
      lcd_clear();
      lcd_backlight(false);
      delay(6000);
      lcd_backlight(true);
      *hour = 0;
      *minutes = 0;
      btn_old = btn;
      btn_old1 = btn1;
      return CLOCK;
    }
    btn_old = btn;
    btn_old1 = btn1;
  }
}

enum state state_timer(int *hour, int *minutes) {
  int btn = 0, btn_old = 1;
  int btn1 = 0, btn_old1 = 1;
  int btn2 = 0, btn_old2 = 1;
  int btn3 = 0, btn_old3 = 1;
  int min = 0, sec = 0;
  lcd_set_cursor(0, 0);
  lcd_print("timer: ");
  print_number(min / 10, 6);
  print_number(min % 10, 8);
  lcd_set_cursor(0, 10);
  lcd_print_char((char)165);
  lcd_set_cursor(1, 10);
  lcd_print_char((char)165);
  print_number(sec / 10, 11);
  print_number(sec % 10, 14);
  while (true) {
    is_time_up(hour, minutes);
    btn = !digitalRead(BTN1_PIN);
    btn1 = !digitalRead(BTN2_PIN);
    btn2 = !digitalRead(BTN3_PIN);
    btn3 = !digitalRead(BTN4_PIN);
    if (!btn_old && btn) {
      btn_old = btn;
      return FACTORY_RESET;
    }
    if (!btn_old1 && btn1) {
      if (min == 59) {
        (min) = 0;
      } else {
        (min)++;
      }
      lcd_set_cursor(0, 0);
      lcd_print("timer: ");
      print_number(min / 10, 6);
      print_number(min % 10, 8);
      lcd_set_cursor(0, 10);
      lcd_print_char((char)165);
      lcd_set_cursor(1, 10);
      lcd_print_char((char)165);
      print_number(sec / 10, 11);
      print_number(sec % 10, 14);
    }
    if (!btn_old2 && btn2) {
      if (sec == 59) {
        sec = 0;
      } else {
        (sec)++;
      }
      lcd_set_cursor(0, 0);
      lcd_print("timer: ");
      print_number(min / 10, 6);
      print_number(min % 10, 8);
      lcd_set_cursor(0, 10);
      lcd_print_char((char)165);
      lcd_set_cursor(1, 10);
      lcd_print_char((char)165);
      print_number(sec / 10, 11);
      print_number(sec % 10, 14);
    }
    if (!btn_old3 && btn3) {
      while (true) {
        lcd_set_cursor(0, 0);
        lcd_print("timer: ");
        print_number(min / 10, 6);
        print_number(min % 10, 8);
        lcd_set_cursor(0, 10);
        lcd_print_char((char)165);
        lcd_set_cursor(1, 10);
        lcd_print_char((char)165);
        print_number(sec / 10, 11);
        print_number(sec % 10, 14);
        if (sec == 0) {
          sec = 59;
          min--;
        } else {
          sec--;
        }
        if (min == 0 && sec == 0) {
          break;
        }
        delay(1000);
      }
      lcd_clear();
      lcd_set_cursor(0, 0);
      lcd_print("your time");
      lcd_set_cursor(1, 0);
      lcd_print("is over");
      do_light();
      lcd_clear();
    }
    btn_old = btn;
    btn_old1 = btn1;
    btn_old2 = btn2;
    btn_old3 = btn3;
  }
}
