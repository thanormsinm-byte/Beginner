#include "ota_manager.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "config.h"

bool isUpdating = false;

// --- [ตัวแปรสำหรับเก็บเวอร์ชันล่าสุด] ---
String lastServerVersion = "N/A";
String lastServerBuild = "N/A";
// ------------------------------------------

// --- [Print Log - ห้ามแก้/ห้ามลบ/ห้ามแถม] ---
void logOTA(String msg) {
    Serial.printf("[OTA-System] %s\n", msg.c_str());
}

// --- [ฟังก์ชันใหม่สำหรับดึงค่าเวอร์ชันล่าสุดจาก JSON] ---
void fetchServerVersion() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[FetchVer] No WiFi, skipping.");
        return;
    }

    Serial.println("[FetchVer] Checking for latest version info...");
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    if (http.begin(client, URL_JSON_NODE)) {
        int httpCode = http.GET();
        if (httpCode == HTTP_CODE_OK) {
            Serial.println("[FetchVer] JSON Payload Received.");
            StaticJsonDocument<512> doc;
            DeserializationError error = deserializeJson(doc, http.getString());

            if (!error) {
                lastServerVersion = doc["version"].as<String>(); // ดึงค่า "version"
                lastServerBuild = doc["build"].as<String>();     // ดึงค่า "build"
                Serial.printf("[FetchVer] Latest Version: %s, Build: %s\n", lastServerVersion.c_str(), lastServerBuild.c_str());
            } else {
                Serial.println("[FetchVer] ERROR: JSON Parse Failed -> " + String(error.c_str()));
            }
        } else {
            Serial.printf("[FetchVer] ERROR: HTTP Code %d\n", httpCode);
        }
        http.end();
    } else {
        Serial.println("[FetchVer] ERROR: Cannot begin HTTP");
    }
}

// ฟังก์ชันเดิม (processOTA) แก้ไขเพื่อใช้ค่าที่ดึงมาแล้ว
void processOTA(bool force) {
    Serial.println("[OTA-STEP3] processOTA() Started");

    if (WiFi.status() != WL_CONNECTED || isUpdating) {
        Serial.println("[OTA-STEP3] Abort: WiFi not connected or already updating");
        return;
    }

    isUpdating = true;

    WiFiClientSecure client;
    client.setInsecure();

    String binUrl = "";

    // =========================
    // STEP 4 - Fetch JSON (เรามีฟังก์ชัน fetchServerVersion แล้ว แต่ยังต้องดึงเพื่อเอา URL ของไฟล์ .bin)
    // =========================
    Serial.println("[OTA-STEP4] Fetching JSON from server...");
    {
        HTTPClient http;
        if (http.begin(client, URL_JSON_NODE)) {
            int httpCode = http.GET();
            Serial.printf("[OTA-STEP4] HTTP Code: %d\n", httpCode);

            if (httpCode == HTTP_CODE_OK) {
                Serial.println("[OTA-STEP4] Parsing JSON...");
                StaticJsonDocument<512> doc;
                DeserializationError error = deserializeJson(doc, http.getString());

                if (!error) {
                    binUrl = doc["url"].as<String>();
                    // อัปเดตค่าล่าสุดที่นี่ด้วยเพื่อความสดใหม่
                    lastServerVersion = doc["version"].as<String>();
                    lastServerBuild = doc["build"].as<String>();
                    Serial.println("[OTA-STEP4] Firmware URL Found: " + binUrl);
                } else {
                    Serial.println("[OTA-STEP4] ERROR: JSON Parse Failed");
                }
            } else {
                Serial.println("[OTA-STEP4] ERROR: HTTP Request Failed");
            }
            http.end();
        } else {
            Serial.println("[OTA-STEP4] ERROR: Cannot Begin HTTP");
        }
    }

    if (binUrl != "" && binUrl != "null") {
        // =========================
        // STEP 5 - Start Download
        // =========================
        Serial.println("[OTA-STEP5] Starting Firmware Download...");

        httpUpdate.onProgress(update_progress_callback);
        httpUpdate.rebootOnUpdate(true);

        digitalWrite(LED_ALRM, HIGH);

        t_httpUpdate_return ret = httpUpdate.update(client, binUrl);

        if (ret == HTTP_UPDATE_FAILED) {
            Serial.printf("[OTA] Error: %s\n", httpUpdate.getLastErrorString().c_str());
            Serial.println("[OTA-STEP5] Download Failed");
            isUpdating = false;
            digitalWrite(LED_ALRM, LOW);
        }

    } else {
        Serial.println("[OTA-STEP4] ERROR: No URL found in JSON");
        isUpdating = false;
    }
}

// ... ฟังก์ชัน update_progress_callback และส่วนอื่นๆ คงเดิม ...
