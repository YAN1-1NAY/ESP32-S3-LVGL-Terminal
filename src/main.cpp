#include <Arduino.h>
//引入TFT_eSPI
#include <TFT_eSPI.h>
#include "TAMC_GT911.h"
#include <lvgl.h>
#include "screenConfig.h"
#include "mqttService.h"
#include "wifiUtil.h"
#include "mainPage.h"
#include "timeLabel.h"
#include "timeService.h"
#include "HttpUtils.h"

/*
{
  "boxName": "YOUR_DEVICE_ID",
  "phone": "13800000000"
}
*/
void event_handler(lv_event_t *e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED)
    {   
        lv_obj_clean(lv_scr_act());
        //点击屏幕，切换到主页面的UI
        mainPageInit();
    }
}

//串口收到数据时，会调用这个函数
void serialEvent() {
    if(Serial.available()){
     //   String text = Serial.readString();
      //  mqttPulish(mqtt_topic, text.c_str());
    }
    
}

void showImg()
{
    LV_IMG_DECLARE(Snipaste_2026_11_13_11_06_47);
    lv_obj_t *img = lv_img_create(lv_scr_act());
    lv_img_set_src(img, &Snipaste_2026_11_13_11_06_47);
    lv_obj_set_pos(img, 0, 0);
}

void showGif()
{
    LV_IMG_DECLARE(yan);
    lv_obj_t *img = lv_gif_create(lv_scr_act());
    lv_gif_set_src(img, &yan);
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);
   //给屏幕注册个事件，点击屏幕，切换到主页面的UI
    lv_obj_add_event_cb(lv_scr_act(), event_handler, LV_EVENT_CLICKED, NULL);
}
void setup() {
    Serial.begin(115200);
    delay(5000);
    //  wifiInit();
    //  timeSyncFromNet();   //联网对时，写入RTC
    // mqttInit();
    screenInit();
    //初始化主页面的UI
    // mainPageInit();
    //屏幕右上角显示时间，每秒刷新
    // TimeLabel();
    showImg();
    showGif();
}

void loop() {
    screenLoop();
    //mqttLoop();
    delay( 5 );
}