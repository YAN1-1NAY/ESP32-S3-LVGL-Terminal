#ifndef WIFIUTIL_H
#define WIFIUTIL_H
#include <Arduino.h>
#include <WiFi.h>

//开机时读取NVS里保存的凭据并连接WiFi
void wifiInit();
void wifiConnect();

//设置并保存WiFi凭据到NVS（会立即用新凭据重连）
void wifiSetCredential(const char* ssid, const char* pass);

//读取NVS里保存的WiFi凭据
void wifiGetCredential(char* ssid, size_t ssidLen, char* pass, size_t passLen);

#endif
