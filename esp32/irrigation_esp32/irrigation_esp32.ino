#include "DHTesp.h"

#define DHT_PIN 4
#define SOIL_PIN 34
#define RELAY_PIN 23

DHTesp dht;

void setup() {
  Serial.begin(115200);

  dht.setup(DHT_PIN, DHTesp::DHT11);
  analogReadResolution(12);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  Serial.println("TEST CAPTEURS + RELAIS");
}

void loop() {
  int soilValue = analogRead(SOIL_PIN);
  TempAndHumidity data = dht.getTempAndHumidity();

  Serial.println("------------------------");

  Serial.print("Sol: ");
  Serial.println(soilValue);

  if (!isnan(data.temperature) && !isnan(data.humidity)) {
    Serial.print("Temperature: ");
    Serial.print(data.temperature);
    Serial.println(" C");

    Serial.print("Humidite air: ");
    Serial.print(data.humidity);
    Serial.println(" %");
  } else {
    Serial.println("Erreur lecture DHT11");
  }

  Serial.println("RELAIS ON");
  digitalWrite(RELAY_PIN, HIGH);
  delay(3000);

  Serial.println("RELAIS OFF");
  digitalWrite(RELAY_PIN, LOW);
  delay(3000);
}