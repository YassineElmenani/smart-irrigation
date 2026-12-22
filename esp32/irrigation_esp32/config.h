#ifndef CONFIG_H
#define CONFIG_H

// Hardware pins
#define DHT_PIN 4
#define SOIL_PIN 34
#define RELAY_PIN 23

// System configuration
#define SERIAL_BAUD 115200
#define READ_DELAY 2500

// Relay configuration
#define PUMP_ON HIGH
#define PUMP_OFF LOW

// Device identification
#define DEVICE_ID "esp32-gr2-01"

// Communication intervals
#define TELEMETRY_INTERVAL_MS 15000UL // sends measurements every 15 seconds.
#define WIFI_RETRY_INTERVAL_MS 10000UL // controls how frequently we attempt reconnection.

// HTTP timeout (milliseconds)
#define HTTP_TIMEOUT_MS 1500 // limits how long an HTTP operation waits

#endif
