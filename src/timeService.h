#ifndef TIME_SERVICE_H
#define TIME_SERVICE_H
#include <Arduino.h>

//从互联网对时，成功后写入RTC（同步调用，会短暂阻塞）
bool timeSyncFromNet();

//读取当前时间，格式："2026-11-12 19:08:10"
void timeGetString(char* buf, size_t len);

#endif
