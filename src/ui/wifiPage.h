#ifndef WIFI_PAGE_H
#define WIFI_PAGE_H
#include <Arduino.h>
#include <lvgl.h>
//parent：把本页的控件挂到哪个父对象上（这里传 设置 tab）
void wifiPageInit(lv_obj_t * parent);

#endif
