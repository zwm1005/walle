/**
 * @author     B站 李不胖谁胖
 * @version    1.0.0
 * @date       2024-01-14
 */
#include <WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>
#include <ArduinoJson.h> // JSON解析库
#include <string.h>
SoftwareSerial uart1(6, 7); //RX=6,TX=7
// WiFi 凭据：复制 secrets.example.h 为 secrets.h 后填写
#include "secrets.h"
const char *ssid = WIFI_SSID;
const char *password = WIFI_PASSWORD;

// MQTT Broker
const char *mqtt_broker = MQTT_BROKER;
const char *topic = MQTT_TOPIC;
const char *mqtt_username = MQTT_USERNAME;
const char *mqtt_password = MQTT_PASSWORD;
const int mqtt_port = MQTT_PORT;
// 合宙ESP32 C3板载Led引脚
const int board_led_left = 12;
const int board_led_right = 13;
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  // 初始化串口
  Serial.begin(115200);
  uart1.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, 0, 1);
  pinMode(board_led_left, OUTPUT);
  pinMode(board_led_right, OUTPUT);
  digitalWrite(board_led_left, HIGH);
  digitalWrite(board_led_right, LOW);
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);
  // 连接wifi
  WiFi.begin(ssid, password);
  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStart < 20000) {
    delay(500);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the WiFi network");
  // 连接mqtt broker
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  int mqttTry = 0;
  while (!client.connected() && WiFi.status() == WL_CONNECTED && mqttTry++ < 3) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Mqtt broker已连接");
    } else {
      Serial.println("Mqtt broker连接失败 state:");
      Serial.print(client.state());
      delay(2000);
    }
  }
  // 发送消息
  client.publish(topic, "Hi EMQX I'm ESP32");
  // 订阅消息topic
  client.subscribe(topic);
}

// led交替闪烁
void setLed() {
  int currentLevelLeft = digitalRead(board_led_left);
  int currentLevelRight = digitalRead(board_led_right);
  if (currentLevelLeft == LOW) {
    digitalWrite(board_led_left, HIGH);
  }
  if (currentLevelLeft == HIGH) {
    digitalWrite(board_led_left, LOW);
  }
  if (currentLevelRight == LOW) {
    digitalWrite(board_led_right, HIGH);
  }
  if (currentLevelRight == HIGH) {
    digitalWrite(board_led_right, LOW);
  }
}

// 处理瓦力眼睛红色激光灯
void handlerRedLed(String msg) {
  String ledLow = "0";
  String ledHigh = "1";
  if (ledHigh == msg) {
    digitalWrite(10, HIGH);
  }
  if (ledLow == msg) {
    digitalWrite(10, LOW);
  }
}

// mqtt回调
void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message:");
  String msg = "";
  for (int i = 0; i < length; i++) {
    msg.concat((char)payload[i]);
  }
  Serial.println(msg);
  // 解析JSON消息
  StaticJsonDocument<256> doc;                            // 创建一个静态大小为 256 字节的 JsonDocument 对象
  DeserializationError error = deserializeJson(doc, msg); // 直接反序列化，移除 new char[] 以修复内存泄漏
  if (error) {
    Serial.print("deserializeJson() failed with code ");
    Serial.println(error.c_str());
    return;
  }
  String commend = doc.containsKey("command")
                       ? doc["command"].as<String>()
                       : doc["commend"].as<String>(); // 兼容 "command"(正确) 与 "commend"(历史拼写)
  String value = doc["value"];                        // 获取年龄属性值
  Serial.print("指令: ");
  Serial.println(commend);
  Serial.print("参数值: ");
  Serial.println(value);
  // 处理瓦力眼睛红色激光灯
  handlerRedLed(commend);
  // 向arduino uno透传指令
  Serial1.println(commend);
  // 板载Led交替闪亮
  setLed();
}

// 非阻塞重连：WiFi/MQTT 断开后在 loop() 中自动重试，不阻塞主循环
// （修复原 setup() 中 while 死循环：连不上时永久卡死、连本地动作都进不去）
unsigned long lastReconnectAttempt = 0;
void ensureConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastReconnectAttempt < 5000) {
      return;
    }
    lastReconnectAttempt = millis();
    WiFi.begin(ssid, password);
    return;
  }
  if (!client.connected()) {
    if (millis() - lastReconnectAttempt < 3000) {
      return;
    }
    lastReconnectAttempt = millis();
    String client_id = "esp32-client-" + String(WiFi.macAddress());
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Mqtt broker已重连");
      client.subscribe(topic);
    }
  }
}

void loop() {
  ensureConnected();
  client.loop();
  // 接收到语音模块的指令之后后向Arduino UNO透传指令
  if (uart1.available() > 0) {
    char commend = uart1.read();
    Serial1.println(commend);
  }
}
