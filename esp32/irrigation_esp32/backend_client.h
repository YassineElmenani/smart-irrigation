
#ifndef BACKEND_CLIENT_H
#define BACKEND_CLIENT_H

#include <WiFi.h>
#include <HTTPClient.h>

#include "config.h"
#include "secrets.h"

// ========================================
// 1. Initialize Wi-Fi
// ========================================

inline void initBackendClient() {

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.println("[WiFi] Connection started");
}


// ========================================
// 2. Maintain Wi-Fi connection
// ========================================

inline void maintainBackendConnection() {

    if (WiFi.status() == WL_CONNECTED) {
        return;
    }

    static unsigned long lastReconnectAttempt = 0;
    unsigned long currentTime = millis();

    if (currentTime - lastReconnectAttempt >= WIFI_RETRY_INTERVAL_MS) {

        Serial.println("[WiFi] Reconnecting...");

        WiFi.reconnect();

        lastReconnectAttempt = currentTime;
    }
}


// ========================================
// 3. Send telemetry to FastAPI
// ========================================

inline bool sendTelemetry(
    float soilMoisture,
    float temperature,
    float airHumidity,
    const char* prediction,
    const char* pumpStatus
) {

    // Do not attempt HTTP communication without Wi-Fi
    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("[HTTP] Wi-Fi unavailable. Telemetry skipped.");

        return false;
    }

    WiFiClient networkClient;
    HTTPClient http;

    // Build the endpoint
    String endpoint = String(BACKEND_BASE_URL);

    // Remove trailing slashes if present
    while (endpoint.endsWith("/")) {
        endpoint.remove(endpoint.length() - 1);
    }

    endpoint += "/api/telemetry";

    // Set network timeouts
    http.setConnectTimeout(HTTP_TIMEOUT_MS);
    http.setTimeout(HTTP_TIMEOUT_MS);

    // Initialize the HTTP connection
    if (!http.begin(networkClient, endpoint)) {

        Serial.println("[HTTP] Could not initialize HTTP client.");

        return false;
    }

    // Inform FastAPI that we are sending JSON
    http.addHeader("Content-Type", "application/json");

    // Build JSON payload
    String payload;
    payload.reserve(200);

    payload = "{\"device_id\":\"";
    payload += DEVICE_ID;

    payload += "\",\"soil_moisture\":";
    payload += String(soilMoisture, 1);

    payload += ",\"temperature\":";
    payload += String(temperature, 1);

    payload += ",\"air_humidity\":";
    payload += String(airHumidity, 1);

    payload += ",\"prediction\":\"";
    payload += prediction;

    payload += "\",\"pump_status\":\"";
    payload += pumpStatus;

    payload += "\"}";

    Serial.println("[HTTP] Sending telemetry...");
    Serial.println(payload);

    // Send POST request
    int responseCode = http.POST(payload);

    bool success = (responseCode >= 200 && responseCode < 300);

    if (responseCode > 0) {

        Serial.print("[HTTP] Response code: ");
        Serial.println(responseCode);

        if (success) {
            Serial.println("[HTTP] Telemetry accepted.");
        } else {
            Serial.println("[HTTP] Backend rejected the payload.");

            String responseBody = http.getString();
            Serial.println(responseBody);
        }

    } else {

        Serial.print("[HTTP] Request failed: ");
        Serial.println(responseCode);
    }

    // Release HTTP resources
    http.end();

    return success;
}

#endif
