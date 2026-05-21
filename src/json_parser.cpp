#include "json_parser.h"
#include <ArduinoJson.h>

void parseAndPrint(const String& payload) {
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.printf("  JSON 解析失败: %s\n", err.c_str());
    return;
  }

  JsonArray chnList = doc["properties"]["chnList"].as<JsonArray>();
  if (chnList.isNull()) {
    Serial.println("  未找到 chnList 字段");
    return;
  }

  Serial.printf("  共 %d 个通道数据:\n", chnList.size());
  bool anyOne = false;
  for (JsonObject chn : chnList) {
    const char* chnCode = chn["chnCode"];
    int data            = chn["data"];
    Serial.printf("    通道: %-10s  值: %d\n", chnCode, data);
    if (data == 1) anyOne = true;
  }

  digitalWrite(15, anyOne ? LOW : HIGH);
  Serial.printf("  GPIO15: %s\n", anyOne ? "LOW（低电平）" : "HIGH（高电平）");
}
