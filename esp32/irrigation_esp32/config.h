#ifndef CONFIG_H
#define CONFIG_H

// Pins des capteurs et actionneurs
#define DHT_PIN 4
#define SOIL_PIN 34
#define RELAY_PIN 23

// Configuration du système
#define SERIAL_BAUD 115200
#define READ_DELAY 2500

// Relais : HIGH = pompe ON, LOW = pompe OFF
#define PUMP_ON HIGH
#define PUMP_OFF LOW

#endif