#include "config.h"
#include "sensors.h"
#include "tinyml_model.h"
#include "backend_client.h"

// Calibration à compléter avec les mesures réelles
const int DRY_SOIL_RAW = 3000;
const int WET_SOIL_RAW = 1500;

void setup() {

    Serial.begin(SERIAL_BAUD);

    // Initialisation des capteurs
    initSensors();

    // Initialisation du relais
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, PUMP_OFF);

    // Initialize backend communication
    initBackendClient();
    Serial.println();
    Serial.println("SMART IRRIGATION - TINYML");
    Serial.println("Systeme initialise !");
}

void loop() {
    maintainBackendConnection();
    // 1. Lecture des capteurs
    int soilRaw = readSoilRaw();
    TempAndHumidity air = readAirData();

    Serial.println("----------------------------");

    // 2. Affichage RAW du sol
    Serial.print("Sol RAW: ");
    Serial.println(soilRaw);

    // 3. Vérification du DHT11
    if (isnan(air.temperature) || isnan(air.humidity)) {

        Serial.println("Erreur lecture DHT11");
        Serial.println("Pompe OFF par securite");

        digitalWrite(RELAY_PIN, PUMP_OFF);

        delay(READ_DELAY);
        return;
    }

    // 4. Affichage des données atmosphériques
    Serial.print("Temperature: ");
    Serial.print(air.temperature);
    Serial.println(" C");

    Serial.print("Humidite air: ");
    Serial.print(air.humidity);
    Serial.println(" %");

    // 5. Vérification de la calibration
    if (DRY_SOIL_RAW <= WET_SOIL_RAW) {

        Serial.println("Calibration du sol non configuree");
        Serial.println("Mesure RAW uniquement");
        Serial.println("Pompe OFF par securite");

        digitalWrite(RELAY_PIN, PUMP_OFF);

        delay(READ_DELAY);
        return;
    }

    // 6. Conversion RAW en humidité (%)
    float soilMoisture =
        (float)(DRY_SOIL_RAW - soilRaw) * 100.0 /
        (DRY_SOIL_RAW - WET_SOIL_RAW);

    soilMoisture = constrain(soilMoisture, 0.0, 100.0);

    Serial.print("Humidite du sol: ");
    Serial.print(soilMoisture);
    Serial.println(" %");

    // 7. Prédiction TinyML
    int prediction = predict_irrigation(
        soilMoisture,
        air.temperature,
        air.humidity
    );

    // 8. Décision et commande de la pompe
    if (prediction == 1) {

        Serial.println("Prediction: IRRIGATE");

        digitalWrite(RELAY_PIN, PUMP_ON);

        Serial.println("POMPE ON");
    }
    else {

        Serial.println("Prediction: NO IRRIGATION");

        digitalWrite(RELAY_PIN, PUMP_OFF);

        Serial.println("POMPE OFF");
    }

    // ========================================
    // Send telemetry periodically
    // ========================================

    static unsigned long lastTelemetryTime = 0;

    unsigned long currentTime = millis();

    if (currentTime - lastTelemetryTime >= TELEMETRY_INTERVAL_MS) {

      lastTelemetryTime = currentTime;

      const char* predictionText =
          (prediction == 1) ? "irrigate" : "no_irrigate";

      const char* pumpStatusText =
          (digitalRead(RELAY_PIN) == PUMP_ON) ? "on" : "off";

      sendTelemetry(
          soilMoisture,
          air.temperature,
          air.humidity,
          predictionText,
          pumpStatusText
       );
    }

    Serial.println("Nouveau cycle dans 2.5 secondes");

    delay(READ_DELAY);
}