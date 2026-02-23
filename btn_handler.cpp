#include <Arduino.h>
#include "btn_handler.h"
#include "config.h"

extern void playTone(int duration); 
extern void reportToHub();          
extern volatile bool btnRequestForceOTA;
extern bool isUpdating; // อ้างอิงจาก ota_manager.cpp

void btnInit() {
    pinMode(BTN_FORCE_OTA, BTN_ACTIVE_LOW ? INPUT_PULLUP : INPUT);
}

void btnLoop() {
    static unsigned long lastBlink = 0;
    
    // ถ้าไม่ได้รับ OTA ให้กระพริบไฟ Alive ปกติ
    if (!isUpdating) {
        if (millis() - lastBlink >= 500) {
            digitalWrite(LED_ALIVE, !digitalRead(LED_ALIVE)); 
            lastBlink = millis();
        }
        
        int raw = digitalRead(BTN_FORCE_OTA);
        bool pressed = (BTN_ACTIVE_LOW) ? (raw == LOW) : (raw == HIGH);
        
        if (pressed) {
            Serial.println("[Button] Physical Button Pressed!");
            playTone(100); 
            reportToHub(); // รายงานตัวทันที
            
            // รอจนปล่อยปุ่ม
            while((BTN_ACTIVE_LOW) ? (digitalRead(BTN_FORCE_OTA) == LOW) : (digitalRead(BTN_FORCE_OTA) == HIGH)) {
                delay(10);
            }
            btnRequestForceOTA = true;
        }
    } else {
        // ถ้ากำลัง OTA ให้กระพริบไฟรัวๆ
        if (millis() - lastBlink >= 100) {
            digitalWrite(LED_ALIVE, !digitalRead(LED_ALIVE)); 
            lastBlink = millis();
        }
    }
}
