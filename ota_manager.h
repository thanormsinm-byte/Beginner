// ใน ota_manager.h เพิ่ม
#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

#include <Arduino.h>

// ประกาศตัวแปรภายนอก (extern) ให้ไฟล์อื่นเห็น
extern String lastServerVersion;
extern String lastServerBuild;

void fetchServerVersion();
void processOTA(bool force);

#endif
