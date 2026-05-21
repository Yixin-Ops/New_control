#include "wifi_handler.h"
#include "mqtt_handler.h"
#include "config.h"
#include <Arduino.h>

void WiFiEvent(WiFiEvent_t event) {
  switch (event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      Serial.printf("WiFi 已连接，IP: %s\n", WiFi.localIP().toString().c_str());
      xTimerStart(mqttReconnectTimer, 0);
      break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      Serial.println("WiFi 断开");
      xTimerStop(mqttReconnectTimer, 0);
      xTimerStart(wifiReconnectTimer, 0);
      break;
    default:
      break;
  }
}

void setupWifi() {
  WiFi.onEvent(WiFiEvent);
  Serial.printf("正在连接 WiFi: %s\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}
