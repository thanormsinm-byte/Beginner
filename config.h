#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- WiFi Settings ---
#define WIFI_SSID "MY_IOT"
#define WIFI_PASS "0819065291"

// --- Hub Settings ---
#define HUB_IP "192.168.1.99" 

// --- Device Identity ---
#define SITE_NAME   "SMK"
#define PLANT_ZONE  "ZN01"
#define DEVICE_NAME "BGNR"

// --- OTA Settings ---
#define OTA_PORT    3232        // [เพิ่ม] กำหนด Port สำหรับ Arduino OTA
#define URL_JSON_NODE "https://raw.githubusercontent.com/thanormsinm-byte/SmartFarmOTA/main/smk-begn.json"

// --- Version (แยกชื่อสำหรับ Node) ---
#define NODE_VERSION    "2.22"
#define NODE_BUILD_DATE "16-Feb-26 07:30"

// Hardware Pins
#define LED_ALIVE      4   
#define LED_WIFI       15   
#define LED_ALRM       13   
#define PIN_BUZR       33 
#define BTN_FORCE_OTA  0
#define BTN_ACTIVE_LOW true 

// --- [ประกาศขา I2C สำหรับ RTC] ---
#define I2C_SDA        21
#define I2C_SCL        22

#endif
