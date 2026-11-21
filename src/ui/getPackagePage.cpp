#include "getPackagePage.h"
#include "HttpUtils.h"


//================= 后台取件请求 =========================
static volatile bool requesting = false;   //是否正在请求
static volatile bool getDone = false;      //请求是否已完成
static char pendingCode[8] = {0};          //待发送的四位取件码
static String getResponse = "";            //服务器返回内容


//后台任务：在独立任务里发HTTP请求，避免阻塞LVGL刷新
static void getPackageTask(void * param)
{
    //把四位取件码拼接到网址末尾，组成完整请求地址
    String url = "http://YOUR_SERVER_HOST:8082/box/getPackage/YOUR_DEVICE_ID/" + String(pendingCode);
    Serial.print("请求网址：");
    Serial.println(url);

    //调用GET请求，取件码通过网址传给服务器
    getResponse = httpGetRequest(url);

    getDone = true;      //通知主循环：请求已结束
    requesting = false;
    vTaskDelete(NULL);
}

//主循环里轮询任务结果，LVGL控件只在这里操作
static void checkGetDone(lv_timer_t * t)
{
    if(!getDone) return;
    getDone = false;
    Serial.print("服务器返回：");
    Serial.println(getResponse);
}

static void sendInput(lv_obj_t * ta)
{
    const char * getCode = lv_textarea_get_text(ta);  // 取出输入框里的取件码
    if(strlen(getCode) != 4) 
    {
        Serial.println("取件码格式错误");
        lv_example_msgbox_1();
        return;
    }
    if(requesting) 
    {
        Serial.println("上一次取件请求还没结束");
        return;
    }
    //保存取件码并启动后台任务，界面回调里不再做网络请求
    strncpy(pendingCode, getCode, sizeof(pendingCode) - 1);
    requesting = true;
    xTaskCreate(getPackageTask, "getPackage", 8192, NULL, 1, NULL);
    lv_textarea_set_text(ta, "");   //立即清空输入框，不用等网络
}

    
//================= 文本框和按钮矩阵=========================
static void btnm_event_handler(lv_event_t * e)
{
    //获取按钮矩阵对象
    lv_obj_t * obj = lv_event_get_target(e);
    //获取文本域对象
    lv_obj_t * ta = (lv_obj_t *)lv_event_get_user_data(e);  
    //获取选中的按钮文本内容
    const char * txt = lv_btnmatrix_get_btn_text(obj, lv_btnmatrix_get_selected_btn(obj));

    //如果用户按下退格键，删除最后一个字符 
    if(strcmp(txt, LV_SYMBOL_BACKSPACE) == 0) 
    {
        lv_textarea_del_char(ta);//删除最后一个字符
    }
    //如果用户按下了换行键，则获取文本区域中的文本
    else if(strcmp(txt, LV_SYMBOL_NEW_LINE) == 0) 
    {
        lv_textarea_get_text(ta);//添加换行符
        sendInput(ta);//确认键：在后台任务里把四位取件码发送给服务器
    }

    else lv_textarea_add_text(ta, txt);//添加选中的按钮文本内容到文本域
    //清空输入框
   // lv_textarea_set_text(ta, "");

}
//===================   按钮矩阵   ===========================

void getPackagePageInit(lv_obj_t * parent)
{
    //取件码输入框：挂在 get 页自己的 tab 上，与 put 页互不影响
    lv_obj_t * ta = lv_textarea_create(parent);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, "请输入取件码");
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 40);
    lv_obj_add_state(ta, LV_STATE_FOCUSED); /*To be sure the cursor is visible*/

    static const char * btnm_map[] = {"1", "2", "3", "\n",
                                      "4", "5", "6", "\n",
                                      "7", "8", "9", "\n",
                                      LV_SYMBOL_BACKSPACE, "0", LV_SYMBOL_NEW_LINE, ""
                                     };
                                     //lv_SYMBOL_WIFI
    lv_obj_t * btnm = lv_btnmatrix_create(parent);
    lv_obj_set_size(btnm, 200, 150);
    lv_obj_align(btnm, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_add_event_cb(btnm, btnm_event_handler, LV_EVENT_VALUE_CHANGED, ta);//添加按钮矩阵的事件回调函数
    lv_obj_clear_flag(btnm, LV_OBJ_FLAG_CLICK_FOCUSABLE); /*To keep the text area focused on button clicks*/
    //键盘用Montserrat字体：heiti_26里没有退格/换行的图标字形，中文默认字体会导致图标显示不出来
    lv_obj_set_style_text_font(btnm, &lv_font_montserrat_20, 0);
    lv_btnmatrix_set_map(btnm, btnm_map);

    //创建定时器，在主循环里检查后台请求是否完成
    lv_timer_create(checkGetDone, 100, ta);
}
//=========================================================================

