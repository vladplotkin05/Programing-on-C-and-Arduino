#include "sensors.h"
#include <DHT.h>

DHT dht(12, DHT11);

void sensors_init() {
    dht.begin();
}

float get_temperature() {
    return dht.readTemperature();
}

int get_humidity() {
    return dht.readHumidity();
}
