#ifndef HTTP_UTILS_H
#define HTTP_UTILS_H
#include "cJSON.h" 
#include <HTTPClient.h>

String httpGetRequest(String url);

//POST请求的函数
String requestPostUrl(String url, String jsonData, String authToken);

//与DeepSeek聊天
String chatWithDeepSeek(String userMessage);

//与DeepSeek聊天（流式输出，边接收边打印）
String chatWithDeepSeekStream(String userMessage);

//获取拼多多时间
long getPddTime();

#endif