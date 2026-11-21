#ifndef MQTT_SERVICE_H
#define MQTT_SERVICE_H

#include <Arduino.h>
#include <PubSubClient.h>
#include "wifiUtil.h"
// MQTT 服务器信息
extern const char* mqtt_server;
extern const int mqtt_port;
extern const char* mqtt_user;
extern const char* mqtt_password;
extern const char* mqtt_topic; // 发布和订阅都用这个主题
extern unsigned long lastMsg;
extern WiFiClient espClient;
extern PubSubClient client;

void mqttInit();
void mqttPulish(const char* topic, const char* payload);
void mqttLoop();

#endif
