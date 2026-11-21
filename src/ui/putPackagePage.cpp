#include "putPackagePage.h"
#include "mqttService.h"
#include "cJSON.h"
#include "commonPage.h"




static void sendInput(lv_obj_t * ta)
{
    const char * phoneNum = lv_textarea_get_text(ta);  // 取出输入框里的手机号
    if(strlen(phoneNum) != 11) 
    {
        Serial.println("手机号格式错误");
        lv_example_msgbox_2();
        return;
    }
    else
    {
    //组装JSON字符串
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "boxName", "YOUR_DEVICE_ID");
    cJSON_AddStringToObject(root, "phone", phoneNum);
    char *jsonStr=cJSON_PrintUnformatted(root);
    mqttPulish(mqtt_topic, jsonStr);                  // 发布到指定主题
    free(jsonStr);
    cJSON_Delete(root);

    //清空输入框
    lv_textarea_set_text(ta, "");
    }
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
        sendInput(ta);
    }

    else lv_textarea_add_text(ta, txt);//添加选中的按钮文本内容到文本域
    

}


//===================   按钮矩阵   ===========================
void putPackagePageInit(lv_obj_t * parent)
{
    //手机号输入框：挂在 put 页自己的 tab 上，与 get 页互不影响
    lv_obj_t * ta = lv_textarea_create(parent);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, "请输入手机号");
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 40);
    lv_obj_add_state(ta, LV_STATE_FOCUSED); /*To be sure the cursor is visible*/

    static const char * btnm_map[] = {"1", "2", "3", "\n",
                                      "4", "5", "6", "\n",
                                      "7", "8", "9", "\n",
                                      LV_SYMBOL_BACKSPACE, "0", LV_SYMBOL_NEW_LINE, ""
                                     };
    lv_obj_t * btnm = lv_btnmatrix_create(parent);
    lv_obj_set_size(btnm, 200, 150);
    lv_obj_align(btnm, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_add_event_cb(btnm, btnm_event_handler, LV_EVENT_VALUE_CHANGED, ta);//添加按钮矩阵的事件回调函数
    lv_obj_clear_flag(btnm, LV_OBJ_FLAG_CLICK_FOCUSABLE); /*To keep the text area focused on button clicks*/
    //键盘用Montserrat字体：heiti_26里没有退格/换行的图标字形，中文默认字体会导致图标显示不出来
    lv_obj_set_style_text_font(btnm, &lv_font_montserrat_20, 0);
    lv_btnmatrix_set_map(btnm, btnm_map);
}


