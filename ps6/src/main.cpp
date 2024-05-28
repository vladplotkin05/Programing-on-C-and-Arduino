#include <Arduino.h>
#include "config.h"
#include "lcd_wrapper.h"
#include "rtc_wrapper.h"
#include "sensors.h"
#include "states.h"
#include "bigNumbers.h"

void setup() {
  // needed from original main() function
  init();

  Serial.begin(9600);
  // while(!Serial.available()){
  //     delay(100);
  // }
  pinMode(BTN1_PIN, INPUT);
  pinMode(BTN2_PIN, INPUT);
  pinMode(BTN3_PIN, INPUT);
  pinMode(BTN4_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // attachInterrupt(digitalPinToInterrupt(2), on_button_press, RISING);

  // init alarm clock modules
  lcd_init();
  clock_init();
  sensors_init();
}

int main() {
  setup();
  // init

  enum state state = CLOCK;
  int hour = 0, minutes = 0;
  // main loop
  // in loop()
  for (;;) {
    switch (state) {
    case CLOCK: {
      lcd_clear();
      state = state_clock(&hour, &minutes);
    }

    break;

    case SHOW_ENV: {
      lcd_clear();
      state = state_show_env(&hour, &minutes);
    }

    break;

    case FACTORY_RESET: {
      lcd_clear();
      state = state_factory_reset(&hour, &minutes);
    }

    break;

    case ALARM: {
      lcd_clear();
      state = state_alarm(&hour, &minutes);
    }

    break;

    case SHOW_DATE: {
      lcd_clear();
      state = state_show_date(&hour, &minutes);
    }

    break;

    case TIMER: {
      lcd_clear();
      state = state_timer(&hour, &minutes);
    }

    break;
    }
  }
}
