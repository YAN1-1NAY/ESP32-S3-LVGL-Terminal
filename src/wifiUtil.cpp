#include "wifiUtil.h"
#include <Preferences.h>

//默认热点（首次开机或NVS为空时使用）
static const char* DEFAULT_SSID = "YOUR_WIFI_SSID";
static const char* DEFAULT_PASSWORD = "YOUR_WIFI_PASSWORD";

static Preferences prefs;
static char currentSsid[33] = {0};
static char currentPass[65] = {0};

//从NVS读取WiFi凭据，没有则用默认值
static void loadCredential()
{
    prefs.begin("wifi", true); //只读模式
    String s = prefs.getString("ssid", "");
    String p = prefs.getString("pass", "");
    prefs.end();

    if (s.length() > 0) {
        strncpy(currentSsid, s.c_str(), sizeof(currentSsid) - 1);
        strncpy(currentPass, p.c_str(), sizeof(currentPass) - 1);
    } else {
        strncpy(currentSsid, DEFAULT_SSID, sizeof(currentSsid) - 1);
        strncpy(currentPass, DEFAULT_PASSWORD, sizeof(currentPass) - 1);
    }
}

void wifiGetCredential(char* ssid, size_t ssidLen, char* pass, size_t passLen)
{
    if (currentSsid[0] == '\0') loadCredential();
    strncpy(ssid, currentSsid, ssidLen - 1);
    ssid[ssidLen - 1] = '\0';
    strncpy(pass, currentPass, passLen - 1);
    pass[passLen - 1] = '\0';
}

void wifiSetCredential(const char* ssid, const char* pass)
{
    strncpy(currentSsid, ssid, sizeof(currentSsid) - 1);
    currentSsid[sizeof(currentSsid) - 1] = '\0';
    strncpy(currentPass, pass, sizeof(currentPass) - 1);
    currentPass[sizeof(currentPass) - 1] = '\0';

    //保存到NVS
    prefs.begin("wifi", false);
    prefs.putString("ssid", currentSsid);
    prefs.putString("pass", currentPass);
    prefs.end();

    Serial.printf("[WiFi] 凭据已保存: SSID=%s\n", currentSsid);

    //用新凭据重连
    WiFi.disconnect(true, true);
    delay(200);
    WiFi.begin(currentSsid, currentPass);
}

void wifiInit() {
    Serial.begin(115200);
    delay(10);

    loadCredential();

    Serial.println();
    Serial.print("[WiFi] Connecting to ");
    Serial.println(currentSsid);

    WiFi.begin(currentSsid, currentPass);

    int tryDelay = 500;
    int numberOfTries = 20;

    while (true) {
        switch(WiFi.status()) {
          case WL_NO_SSID_AVAIL:
            Serial.println("[WiFi] SSID not found");
            break;
          case WL_CONNECT_FAILED:
            Serial.print("[WiFi] Failed - WiFi not connected! Reason: ");
            return;
            break;
          case WL_CONNECTION_LOST:
            Serial.println("[WiFi] Connection was lost");
            break;
          case WL_SCAN_COMPLETED:
            Serial.println("[WiFi] Scan is completed");
            break;
          case WL_DISCONNECTED:
            Serial.println("[WiFi] WiFi is disconnected");
            break;
          case WL_CONNECTED:
            Serial.println("[WiFi] WiFi is connected!");
            Serial.print("[WiFi] IP address: ");
            Serial.println(WiFi.localIP());
            return;
            break;
          default:
            Serial.print("[WiFi] WiFi Status: ");
            Serial.println(WiFi.status());
            break;
        }
        delay(tryDelay);

        if(numberOfTries <= 0){
          Serial.print("[WiFi] Failed to connect to WiFi!");
          WiFi.disconnect();
          return;
        } else {
          numberOfTries--;
        }
    }
}

void wifiConnect() {
    wifiInit();
}
