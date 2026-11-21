#include "timeService.h"
#include <HTTPClient.h>
#include <sys/time.h>
#include <time.h>
#include "cJSON.h"

//拼多多服务器时间接口，返回 {"server_time":1794486639390}（13位毫秒时间戳）
static const char* TIME_API_URL = "http://api.pinduoduo.com/api/server/_stm";

//从互联网对时，成功后写入RTC
bool timeSyncFromNet()
{
    HTTPClient http;
    http.begin(TIME_API_URL);
    http.setTimeout(5000);

    int httpCode = http.GET();
    if (httpCode != HTTP_CODE_OK)
    {
        Serial.printf("[TIME] 对时失败, httpCode=%d\n", httpCode);
        http.end();
        return false;
    }

    String payload = http.getString();
    http.end();

    //解析JSON，取出毫秒时间戳
    cJSON* root = cJSON_Parse(payload.c_str());
    if (root == NULL)
    {
        Serial.println("[TIME] 时间接口返回解析失败");
        return false;
    }
    cJSON* item = cJSON_GetObjectItem(root, "server_time");
    if (!cJSON_IsNumber(item))
    {
        Serial.println("[TIME] 返回中没有 server_time");
        cJSON_Delete(root);
        return false;
    }
    //13位时间戳超出int范围，用double读取
    double ms = item->valuedouble;
    cJSON_Delete(root);

    if (ms < 1000000000000.0 || ms > 9999999999999.0)
    {
        Serial.println("[TIME] 时间戳不合法");
        return false;
    }

    //设置东八区时区
    setenv("TZ", "CST-8", 1);
    tzset();

    //写入系统时间（ESP32内部RTC）
    struct timeval tv;
    tv.tv_sec = (time_t)(ms / 1000);
    tv.tv_usec = (suseconds_t)((uint64_t)ms % 1000) * 1000;
    settimeofday(&tv, NULL);

    char buf[32];
    timeGetString(buf, sizeof(buf));
    Serial.printf("[TIME] 对时成功: %s\n", buf);
    return true;
}

//读取当前时间并格式化
void timeGetString(char* buf, size_t len)
{
    time_t now = time(NULL);
    struct tm t;
    localtime_r(&now, &t);
    strftime(buf, len, "%Y-%m-%d %H:%M:%S", &t);
}
