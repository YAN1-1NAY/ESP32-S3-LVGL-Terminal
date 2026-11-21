#include "HttpUtils.h"

// ===== 硅基流动（SiliconFlow）配置 =====
// 统一在这里改 API Key / 地址 / 模型，避免多个函数里重复写
static const char* SILICONFLOW_API_KEY = "YOUR_SILICONFLOW_API_KEY";
static const char* SILICONFLOW_CHAT_URL = "https://api.siliconflow.cn/v1/chat/completions";
// 可选：deepseek-ai/DeepSeek-V4.1-Flash、deepseek-ai/DeepSeek-V4-Pro 等
static const char* SILICONFLOW_MODEL = "deepseek-ai/DeepSeek-V4.1-Flash";


//通用POST请求：返回响应体（失败时返回空串或错误响应体）
String requestPostUrl(String url, String jsonData, String authToken)
{
    HTTPClient http;
    http.begin(url);
    http.addHeader("Content-Type", "application/json");//addHeader 添加请求头
    http.addHeader("Authorization", "Bearer " + authToken);//addHeader 添加请求头
    http.setTimeout(60000);   // 大模型推理较慢，超时时间给足

    Serial.println("发送POST请求...");

    int httpCode = http.POST(jsonData);
    String payload = "";

    if (httpCode > 0) {
        // 不管成功还是4xx/5xx，都读出来，方便排查问题
        payload = http.getString();
        if (httpCode != HTTP_CODE_OK) {
            Serial.printf("[HTTP] POST %d: %s\n", httpCode, payload.c_str());
        }
    } else {
        Serial.printf("[HTTP] POST... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
    return payload;
}

String httpGetRequest(String url) {
    HTTPClient http;
    //"http://api.pinduoduo.com/api/server/_stm"
    http.begin(url); //HTTP

    // 发送GET请求
    int httpCode = http.GET();

    String payload = "";

    // httpCode will be negative on error
    if(httpCode > 0) {
      // file found at server
      if(httpCode == HTTP_CODE_OK) {
          payload = http.getString();
      }
  } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
  }

  

  http.end();

  return payload;
}

//与DeepSeek聊天
/**
 * {
  "messages": [
    {
      "content": "You are a helpful assistant",
      "role": "system"
    },
    {
      "content": "Hi",
      "role": "user"
    }
  ],
  "model": "deepseek-v4-pro",
  "thinking": {
    "type": "disabled"
  },
  "reasoning_effort": "high",
  "max_tokens": 4096,
  "response_format": {
    "type": "text"
  },
  "stream": false
}
 */

 String chatWithDeepSeek(String userMessage)
{
    Serial.println("调用DeepSeek API...");
    
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "model", SILICONFLOW_MODEL);
    cJSON_AddBoolToObject(root, "stream", false);//聊天一次性的，发信息给deepseek，deepseek准备好数据以后一次性返回
    
    cJSON *messages = cJSON_CreateArray();
    
    cJSON *systemMsg = cJSON_CreateObject();
    cJSON_AddStringToObject(systemMsg, "role", "system");
    cJSON_AddStringToObject(systemMsg, "content", "You are a helpful assistant.");
    cJSON_AddItemToArray(messages, systemMsg);
    
    cJSON *userMsg = cJSON_CreateObject();
    cJSON_AddStringToObject(userMsg, "role", "user");
    cJSON_AddStringToObject(userMsg, "content", userMessage.c_str());
    cJSON_AddItemToArray(messages, userMsg);
    
    cJSON_AddItemToObject(root, "messages", messages);
    
    char *jsonString = cJSON_PrintUnformatted(root);
    String jsonData = String(jsonString);
    free(jsonString);
    cJSON_Delete(root);
    
    String response = requestPostUrl(SILICONFLOW_CHAT_URL, jsonData, SILICONFLOW_API_KEY);
    cJSON *responseRoot = cJSON_Parse(response.c_str());
    if(responseRoot == NULL) {
        Serial.println("JSON解析失败");
        Serial.println(response);
        return "错误：无法解析响应";
    }
    
    String result = "";
    cJSON *choices = cJSON_GetObjectItem(responseRoot, "choices");
    if(choices == NULL || cJSON_GetArraySize(choices) == 0) {
        // 接口报错时一般是 {"code":..., "message":"..."} 这种结构
        Serial.println("响应中没有choices");
        Serial.println(response);
        cJSON_Delete(responseRoot);
        return "错误：" + response;
    }

    cJSON *firstChoice = cJSON_GetArrayItem(choices, 0);
    cJSON *message = cJSON_GetObjectItem(firstChoice, "message");
    cJSON *content = cJSON_GetObjectItem(message, "content");

    if(content != NULL && content->valuestring != NULL) {
        result = String(content->valuestring);
    }
    Serial.println("DeepSeek响应成功");
    
    cJSON_Delete(responseRoot);
    return result;
}

/**
 * data: {"choices":[{"delta":{"content":"你"}}]}
    data: {"choices":[{"delta":{"content":"好"}}]}
    data: {"choices":[{"delta":{"content":"！"}}]}
    data: [DONE]
 */
String chatWithDeepSeekStream(String userMessage)
{
    // 初始化HTTP连接
    HTTPClient http;
    http.begin(SILICONFLOW_CHAT_URL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "Bearer " + String(SILICONFLOW_API_KEY));
    http.setTimeout(30000);

    Serial.println("发送流式请求...");

    // 构建JSON请求体
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "model", SILICONFLOW_MODEL);
    cJSON_AddBoolToObject(root, "stream", true);

    cJSON *messages = cJSON_CreateArray();
    cJSON *userMsg = cJSON_CreateObject();
    cJSON_AddStringToObject(userMsg, "role", "user");
    cJSON_AddStringToObject(userMsg, "content", userMessage.c_str());
    cJSON_AddItemToArray(messages, userMsg);
    cJSON_AddItemToObject(root, "messages", messages);

    // JSON转字符串
    char *jsonStr = cJSON_PrintUnformatted(root);
    String jsonData = String(jsonStr);
    free(jsonStr);
    cJSON_Delete(root);

    // 发送POST请求
    int httpCode = http.POST(jsonData);
    Serial.printf("HTTP状态码: %d\n", httpCode);

    String fullResponse = "";

    // 处理成功响应
    if (httpCode == HTTP_CODE_OK) {
        WiFiClient *stream = http.getStreamPtr();

        // 持续读取流式数据
        while (http.connected()) {
            while (stream->available()) {
                // 按行读取数据
                String line = stream->readStringUntil('\n');
                line.trim();

                if (line.length() == 0) continue;

                // 检测结束标志
                if (line == "data: [DONE]") {
                    Serial.println("\n\n流式接收结束");
                    http.end();
                    return fullResponse;
                }

                // 处理data行
                if (line.startsWith("data: ")) {
                    String jsonPart = line.substring(6);
                    cJSON *root = cJSON_Parse(jsonPart.c_str());

                    if (root) {
                        cJSON *choices = cJSON_GetObjectItem(root, "choices");

                        if (choices && cJSON_GetArraySize(choices) > 0) {
                            cJSON *firstChoice = cJSON_GetArrayItem(choices, 0);
                            cJSON *delta = cJSON_GetObjectItem(firstChoice, "delta");

                            if (delta) {
                                cJSON *content = cJSON_GetObjectItem(delta, "content");

                                if (content && content->valuestring) {
                                    String text = content->valuestring;
                                    Serial.print(text);
                                    fullResponse += text;
                                }
                            }
                        }

                        cJSON_Delete(root);
                    }
                }
            }

            delay(1);
        }
    } else {
        Serial.printf("HTTP错误: %d\n", httpCode);
        // 打印接口返回的错误信息，方便排查（如 key 无效、模型不存在）
        Serial.println(http.getString());
    }

    http.end();
    return fullResponse;
}

long getPddTime() {
    //1.通过拼多多时间的网址，获取返回的JSON数据{"server_time":1694502400000};
    String strJson = httpGetRequest("http://api.pinduoduo.com/api/server/_stm");
    //2.解析json数据，提取server_time的值
    cJSON *root = cJSON_Parse(strJson.c_str());
    cJSON *serverTime = cJSON_GetObjectItem(root, "server_time");

    long serverTimeValue = serverTime->valuedouble/1000;// 转换为秒级时间戳 ,ms的单片机不一定支持
    cJSON_Delete(root);// 释放内存
   
    return serverTimeValue;
}
