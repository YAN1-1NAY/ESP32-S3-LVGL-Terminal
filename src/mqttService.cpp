#include "mqttService.h"
#include "cJSON.h"

// 变量的真正定义（头文件中只做 extern 声明）
const char* mqtt_server = "YOUR_MQTT_SERVER";
const int mqtt_port = 1883;
const char* mqtt_user = "YOUR_MQTT_USER";
const char* mqtt_password = "YOUR_MQTT_PASSWORD";
const char* mqtt_topic = "YOUR_MQTT_TOPIC";
const char* mqtt_Sub_topic = "YOUR_MQTT_SUB_TOPIC";
unsigned long lastMsg = 0;
WiFiClient espClient;
PubSubClient client(espClient);

// MQTT 断线重连（只尝试一次，避免阻塞 LVGL 刷新）
void mqttReconnect() {
  if (client.connected()) return;

  Serial.print("Attempting MQTT connection...");
  // 用MAC地址生成固定客户端ID：同一设备每次重启ID不变，
  // broker会直接顶替旧会话，避免反复重启产生大量僵尸连接占满服务器
  String clientId = "esp32_" + WiFi.macAddress();
  clientId.replace(":", "");
  if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
    Serial.println("已连接");
    client.subscribe(mqtt_Sub_topic); // 连接成功后订阅主题
   // client.publish(mqtt_topic, "hello"); // 发布上线通知
  } else {
    Serial.print("失败, rc=");
    Serial.print(client.state());
    Serial.println("，稍后重试");
  }
}
// MQTT 收到消息的回调
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("] ");
    // 拷贝消息并补上结束符，便于按字符串处理
    char message[length + 1];
    memcpy(message, payload, length);
    message[length] = '\0';
    Serial.println(message);

    // 解析 JSON，取出 boxId
    cJSON* root = cJSON_Parse(message);
    if (root == NULL) {
        Serial.println("[JSON] 解析失败");
        return;
    }
    cJSON* boxIdItem = cJSON_GetObjectItem(root, "boxId");
    int boxId = boxIdItem->valueint;
    if(boxId ==-1){
        Serial.println("快递柜无空余空间,无法存放\n");
    }
    else{
        Serial.printf("当前快递存放在%d号柜子\n", boxId);
    }
    cJSON_Delete(root);
}
void mqttInit(){
    client.setBufferSize(512);          //默认256可能偏小，这里显式设置
    client.setServer(mqtt_server, mqtt_port);//设置mqtt服务器地址和端口
    client.setCallback(mqttCallback);//设置回调函数
}

void mqttPulish(const char* topic, const char* payload){
    if (!client.connected()) {   //未连接时直接丢弃，并打印提示
        Serial.println("[MQTT] 未连接，消息未发送");
        return;
    }
    client.publish(topic, payload);
}

void mqttLoop(){
    if (!client.connected()) {
        //每 5 秒尝试重连一次，不阻塞界面
        if (millis() - lastMsg > 5000) {
            lastMsg = millis();
            mqttReconnect();
        }
    }
    client.loop(); // 处理订阅消息
}
