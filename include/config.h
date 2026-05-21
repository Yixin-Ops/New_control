#pragma once

const char* const WIFI_SSID      = "BOLU";
const char* const WIFI_PASSWORD  = "BL86588330D34";

const char* const MQTT_BROKER    = "47.112.116.248";
const int         MQTT_PORT      = 1883;
const char* const MQTT_CLIENT_ID = "esp32-client-001";

const char* const MQTT_TOPICS[] = {
  "sys/HYSH8-85WF/008D/client/dp/update",
  "sys/HYSH8-85WF/008D/client/cmd/heartbeat"
};
const int MQTT_TOPIC_COUNT = 2;
