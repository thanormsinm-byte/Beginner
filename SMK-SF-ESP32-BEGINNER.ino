#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>
#include <time.h>
#include <Wire.h>
#include <RTClib.h>
#include <ArduinoJson.h>
#include "esp_mac.h"
#include "config.h"
#include "btn_handler.h"
#include "ota_manager.h"
#include "web_update_handler.h"

WebServer server(80);
RTC_DS3231 rtc;
unsigned long lastTick = 0;
String hostName = "";
volatile bool btnRequestForceOTA = false;

extern bool isUpdating;

// --- [Print Log - ห้ามแก้/ห้ามลบ/ห้ามแถม] ---
void playTone(int duration) {
    tone(PIN_BUZR, 2000, duration);
    delay(duration);
    noTone(PIN_BUZR);
}

void reportToHub() {
    if (WiFi.status() == WL_CONNECTED && !isUpdating) {
        WiFiClient client;
        HTTPClient http;

        String url = "http://" + String(HUB_IP) + "/heartbeat?id=" + hostName +
                     "&ip=" + WiFi.localIP().toString() +
                     "&ver=" + NODE_VERSION +
                     "&build=" + String(NODE_BUILD_DATE);

        url.replace(" ", "%20");

        http.begin(client, url);
        int httpCode = http.GET();
        if (httpCode > 0) {
            Serial.printf("[Hub] Reported: %d\n", httpCode);
        }
        http.end();
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(LED_ALIVE, OUTPUT);
    pinMode(LED_WIFI, OUTPUT);
    pinMode(LED_ALRM, OUTPUT);
    pinMode(PIN_BUZR, OUTPUT);

    btnInit();

    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    hostName = String(SITE_NAME) + "-" + String(PLANT_ZONE) + "-" + String(DEVICE_NAME) +
               "-" + String(mac[4], HEX) + String(mac[5], HEX);
    hostName.toUpperCase();

    WiFi.begin(WIFI_SSID, WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    digitalWrite(LED_WIFI, HIGH);
    playTone(200);
    Serial.println("\n[WiFi] Connected: " + hostName);

    MDNS.begin(hostName.c_str());

    ArduinoOTA.setPort(OTA_PORT);
    ArduinoOTA.setHostname(hostName.c_str());
    ArduinoOTA.begin();

    // =========================
    // STEP 1 - Dashboard Command
    // =========================
    server.on("/execute_ota", []() {
        Serial.println("[OTA-STEP1] Dashboard Command Received");
        playTone(150);
        btnRequestForceOTA = true;
        server.send(200, "text/plain", "OK");
    });

    server.on("/force_report", []() {
        reportToHub();
        server.send(200, "text/plain", "Reported");
    });

    webUpdateInit();
    server.begin();

    reportToHub();
}

void loop() {
    server.handleClient();
    ArduinoOTA.handle();
    btnLoop();

    // =========================
    // STEP 2 - Flag Check
    // =========================
    if (btnRequestForceOTA) {
        Serial.println("[OTA-STEP2] Flag Detected -> Calling processOTA()");
        btnRequestForceOTA = false;
        processOTA(true);
    }

    if (millis() - lastTick >= 30000) {
        lastTick = millis();
        reportToHub();
    }
}
