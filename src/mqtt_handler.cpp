#include "mqtt_handler.h"
#include "config.h"
#include "json_parser.h"
#include <Arduino.h>
#include <WiFi.h>

AsyncMqttClient mqttClient;
TimerHandle_t   mqttReconnectTimer;
TimerHandle_t   wifiReconnectTimer;

static int expectedSubscriptions  = 0;
static int completedSubscriptions = 0;

void connectMQTT(TimerHandle_t xTimer) {
  Serial.printf("正在连接 MQTT: %s ...\n", MQTT_BROKER);
  mqttClient.connect();
}

void connectWiFi(TimerHandle_t xTimer) {
  Serial.printf("正在连接 WiFi: %s\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void onMqttConnect(bool sessionPresent) {
  Serial.printf("✅ MQTT 已连接！SessionPresent=%d\n", sessionPresent);
  expectedSubscriptions  = 0;
  completedSubscriptions = 0;

  for (int i = 0; i < MQTT_TOPIC_COUNT; i++) {
    expectedSubscriptions++;
    uint16_t packetId = mqttClient.subscribe(MQTT_TOPICS[i], 1);
    Serial.printf("已订阅: %s  (Packet ID: %u)\n", MQTT_TOPICS[i], packetId);
  }
}

void onMqttDisconnect(AsyncMqttClientDisconnectReason reason) {
  Serial.printf("❌ MQTT 断开，原因码: %d\n", (int)reason);
  if (WiFi.isConnected()) {
    xTimerStart(mqttReconnectTimer, 0);
  }
}

void onMqttMessage(char* topic, char* payload,
                   AsyncMqttClientMessageProperties properties,
                   size_t len, size_t index, size_t total) {
  String message = String((char*)payload, len);
  Serial.println("-------------------------------");
  Serial.printf("[收到消息] 话题: %s\n", topic);
  Serial.printf("[原始内容] %s\n", message.c_str());
  parseAndPrint(message);
  Serial.println("-------------------------------");
}

void onMqttSubscribe(uint16_t packetId, uint8_t qos) {
  completedSubscriptions++;
  Serial.printf("📬 订阅确认！Packet ID: %u  QoS: %u\n", packetId, qos);
  if (completedSubscriptions >= expectedSubscriptions && expectedSubscriptions > 0) {
    Serial.println("✅ 所有主题订阅完成，MQTT 准备就绪！");
  }
}

void setupMqtt() {
  mqttReconnectTimer = xTimerCreate("mqttTimer", pdMS_TO_TICKS(2000),
                                    pdFALSE, (void*)0, connectMQTT);
  wifiReconnectTimer = xTimerCreate("wifiTimer", pdMS_TO_TICKS(2000),
                                    pdFALSE, (void*)0, connectWiFi);

  mqttClient.onConnect(onMqttConnect);
  mqttClient.onDisconnect(onMqttDisconnect);
  mqttClient.onMessage(onMqttMessage);
  mqttClient.onSubscribe(onMqttSubscribe);
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setClientId(MQTT_CLIENT_ID);
}
