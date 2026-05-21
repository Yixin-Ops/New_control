#include <Arduino.h>
#include "mqtt_handler.h"
#include "wifi_handler.h"

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n===== ESP32 AsyncMqttClient 数据接收 =====");

  setupMqtt();
  setupWifi();

  pinMode(15, OUTPUT);
}

void loop() {
  // AsyncMqttClient 完全异步，loop 里不需要任何操作
}
