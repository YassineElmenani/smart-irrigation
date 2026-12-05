#ifndef SENSORS_H
#define SENSORS_H

#include <DHTesp.h>
#include "config.h"

DHTesp dht;

// Initialisation des capteurs
void initSensors() {
    dht.setup(DHT_PIN, DHTesp::DHT11);
    analogReadResolution(12);
}

// Lecture du capteur d'humidité du sol
int readSoilRaw() {
    return analogRead(SOIL_PIN);
}

// Lecture du DHT11
TempAndHumidity readAirData() {
    return dht.getTempAndHumidity();
}

#endif