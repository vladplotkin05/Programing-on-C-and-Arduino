#include"alarm.h"
#include"config.h"
#include "rtc_wrapper.h"

void do_light() {
  bool ledState = false;
  while (true) {
    static unsigned long lastMillis = 0;
    if (digitalRead(BTN1_PIN) || digitalRead(BTN2_PIN) ||
        digitalRead(BTN3_PIN) || digitalRead(BTN4_PIN)) {
      //   digitalRead(LIGHT_REZ)) {
      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
      return;
    }
    if (millis() - lastMillis >= 500) {
      lastMillis = millis();
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      digitalWrite(BUZZER_PIN, ledState);
    }
  }
}

void is_time_up(int *hour, int *minutes) {
  if (*hour == (int)get_hours() && *minutes == (int)get_minutes()) {
    do_light();
    (*minutes)--;
  }
}