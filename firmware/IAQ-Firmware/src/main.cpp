#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    Serial.println("IAQ Monitoring System Started!");
}

void loop() {
    Serial.println("ESP8266 is working!");
    delay(2000);
}