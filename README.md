# ESP32 AsyncMqttClient 数据接收

基于 ESP32 + AsyncMqttClient 的 MQTT 数据接收项目，订阅指定 Topic 后解析 JSON 通道数据并控制 GPIO 输出。

---

## 功能

- 连接 WiFi，断线自动重连
- 连接 MQTT Broker，断线自动重连
- 订阅多个 Topic，接收并解析 JSON 格式的通道数据
- 根据任意通道值为 `1` 时，拉低 GPIO15（否则拉高）

---

## 文件结构

```
src/
├── config.h          # WiFi / MQTT 配置（改这里就够了）
├── json_parser.h
├── json_parser.cpp   # JSON 解析 + GPIO 控制
├── mqtt_handler.h
├── mqtt_handler.cpp  # MQTT 回调、重连定时器、setupMqtt()
├── wifi_handler.h
├── wifi_handler.cpp  # WiFi 事件处理、setupWifi()
└── main.cpp          # setup() / loop()
```

---

## 快速上手

### 1. 修改配置

打开 `src/config.h`，填入你的信息：

```cpp
const char* const WIFI_SSID      = "你的WiFi名";
const char* const WIFI_PASSWORD  = "你的WiFi密码";

const char* const MQTT_BROKER    = "MQTT服务器IP";
const int         MQTT_PORT      = 1883;
const char* const MQTT_CLIENT_ID = "esp32-client-001";

const char* const MQTT_TOPICS[] = {
  "sys/设备型号/设备ID/client/dp/update",
  "sys/设备型号/设备ID/client/cmd/heartbeat"
};
const int MQTT_TOPIC_COUNT = 2;
```

### 2. 编译烧录

使用 PlatformIO（VS Code 插件或命令行）：

```bash
pio run --target upload
```

### 3. 查看输出

打开串口监视器（波特率 115200），连接成功后会看到：

```
===== ESP32 AsyncMqttClient 数据接收 =====
正在连接 WiFi: BOLU
WiFi 已连接，IP: 192.168.x.x
正在连接 MQTT: 47.112.116.248 ...
✅ MQTT 已连接！SessionPresent=0
已订阅: sys/.../dp/update  (Packet ID: 1)
已订阅: sys/.../cmd/heartbeat  (Packet ID: 2)
✅ 所有主题订阅完成，MQTT 准备就绪！
```

收到消息时：

```
-------------------------------
[收到消息] 话题: sys/.../dp/update
[原始内容] {"properties":{"chnList":[{"chnCode":"ch1","data":1}]}}
  共 1 个通道数据:
    通道: ch1         值: 1
  GPIO15: LOW（低电平）
-------------------------------
```

---

## 依赖库

| 库 | 版本 |
|---|---|
| AsyncMqttClient | latest |
| AsyncTCP | 1.1.1 |
| ArduinoJson | latest |

在 `platformio.ini` 的 `lib_deps` 中声明即可自动安装。

---

## GPIO 说明

| 引脚 | 用途 |
|---|---|
| GPIO15 | 任意通道值为 `1` 时输出 LOW，否则输出 HIGH |

---

## 自动重连机制

```
WiFi 断开
  └─ wifiReconnectTimer (2s) ──► WiFi.begin()
       └─ 拿到 IP
            └─ mqttReconnectTimer (2s) ──► mqttClient.connect()

MQTT 断开（WiFi 仍在线）
  └─ mqttReconnectTimer (2s) ──► mqttClient.connect()
```
