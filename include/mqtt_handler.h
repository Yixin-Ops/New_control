#pragma once
#include <AsyncMqttClient.h>
#include <freertos/timers.h>

extern AsyncMqttClient mqttClient;
extern TimerHandle_t   mqttReconnectTimer;
extern TimerHandle_t   wifiReconnectTimer;

void connectMQTT(TimerHandle_t xTimer);
void connectWiFi(TimerHandle_t xTimer);

void onMqttConnect(bool sessionPresent);
void onMqttDisconnect(AsyncMqttClientDisconnectReason reason);
void onMqttMessage(char* topic, char* payload,
                   AsyncMqttClientMessageProperties properties,
                   size_t len, size_t index, size_t total);
void onMqttSubscribe(uint16_t packetId, uint8_t qos);

void setupMqtt();
