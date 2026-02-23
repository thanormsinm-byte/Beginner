#include <Arduino.h>
#include <WebServer.h>
#include <Update.h>
#include "web_update_handler.h"

// --- บอก Compiler ว่า server ถูกสร้างไว้ที่ไฟล์หลักนะ ---
extern WebServer server; 

void webUpdateInit() {
    server.on("/update_manual", HTTP_GET, []() {
        server.send(200, "text/html", "<form method='POST' action='/update_act' enctype='multipart/form-data'><input type='file' name='update'><input type='submit' value='Update'></form>");
    });

    server.on("/update_act", HTTP_POST, []() {
        server.send(200, "text/plain", (Update.hasError()) ? "Update Failed" : "Update Success, Rebooting...");
        delay(1000);
        ESP.restart();
    }, []() {
        HTTPUpload& upload = server.upload();
        if (upload.status == UPLOAD_FILE_START) {
            Serial.printf("Update: %s\n", upload.filename.c_str());
            if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
        } else if (upload.status == UPLOAD_FILE_WRITE) {
            if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) Update.printError(Serial);
        } else if (upload.status == UPLOAD_FILE_END) {
            if (!Update.end(true)) Update.printError(Serial);
        }
    });
    Serial.println("[WEB] Update Handler Initialized.");
}
