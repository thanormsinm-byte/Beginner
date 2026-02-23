#ifndef BTN_HANDLER_H
#define BTN_HANDLER_H

#include <Arduino.h>

void btnInit();
void btnLoop();

extern volatile bool btnRequestForceOTA;
extern bool isUpdating; // ใช้ร่วมกับ ota_manager เพื่อคุมจังหวะไฟรัว

#endif
