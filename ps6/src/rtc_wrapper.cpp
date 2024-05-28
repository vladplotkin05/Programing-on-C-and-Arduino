#include "rtc_wrapper.h"
#include <ThreeWire.h>
#include <RtcDS1302.h>

ThreeWire myWire(4, 5, 2);
RtcDS1302<ThreeWire> Rtc(myWire);




void clock_init(){
    Rtc.Begin();

}

void set_date(const byte day, const byte month, const int year){
    RtcDateTime time = Rtc.GetDateTime();
    RtcDateTime new_date = RtcDateTime(year, month, day, time.Hour(), time.Minute(), time.Second());
    Rtc.SetDateTime(new_date);
    delay(100);
}


void set_time(const byte hours, const byte minutes, const byte seconds){
    RtcDateTime time = Rtc.GetDateTime();
    RtcDateTime new_time = RtcDateTime(time.Year(), time.Month(), time.Day(), hours, minutes, seconds);
    Rtc.SetDateTime(new_time);
}


void set_datetime(const byte day, const byte month, const int year, const byte hours, const byte minutes, const byte seconds){
    RtcDateTime new_datetime = RtcDateTime(year, month, day, hours, minutes, seconds);
    Rtc.SetDateTime(new_datetime);
}

byte get_day(){
   RtcDateTime now = Rtc.GetDateTime();
   return now.Day();
}

byte get_month(){
   RtcDateTime now = Rtc.GetDateTime();
   return now.Month(); 
}

int get_year(){
    RtcDateTime now = Rtc.GetDateTime();
    return now.Year(); 
}

byte get_hours(){
    RtcDateTime now = Rtc.GetDateTime();
    return now.Hour();
}

byte get_minutes(){
    RtcDateTime now = Rtc.GetDateTime();
    return now.Minute();
}

byte get_seconds(){
    RtcDateTime now = Rtc.GetDateTime();
    return now.Second();
}
struct dt now() {
    RtcDateTime currentDateTime = Rtc.GetDateTime();
    struct dt current_dt;
    current_dt.day = currentDateTime.Day();
    current_dt.month = currentDateTime.Month();
    current_dt.year = currentDateTime.Year();
    current_dt.hours = currentDateTime.Hour();
    current_dt.minutes = currentDateTime.Minute();
    current_dt.seconds = currentDateTime.Second();
    return current_dt;
}

