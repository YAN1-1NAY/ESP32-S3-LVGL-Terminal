#ifndef SCREEN_CONFIG_H
#define SCREEN_CONFIG_H
#include <Arduino.h>
#include <lvgl.h>
#include <TFT_eSPI.h>

/**触摸屏引脚（GT911，I2C接口）*/
#define TOUCH_SDA 42
#define TOUCH_SCL 41
#define TOUCH_INT 40
#define TOUCH_RST 39

#include "TAMC_GT911.h"

void screenInit();
void screenLoop();
void lv_example_tabview_2(void);//示例：TabView
void lv_example_textarea_1(void);//示例：文本域

#endif