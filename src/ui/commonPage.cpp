#include "commonPage.h"


static void event_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_msgbox_close(obj);
}

void lv_example_msgbox_1(void)
{
    static const char * btns[] = {"apply", ""};

    lv_obj_t * mbox1 = lv_msgbox_create(NULL, "hello", "取件码error", btns, false);//右上角的×按钮,false 消失; true 显示

    lv_obj_set_style_text_font(lv_msgbox_get_close_btn(mbox1), &lv_font_montserrat_20, 0);  
    lv_obj_add_event_cb(mbox1, event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(mbox1);
}

void lv_example_msgbox_2(void)
{
    static const char * btns[] = {"apply",""};

    lv_obj_t * mbox1 = lv_msgbox_create(NULL, "hello", "手机号error", btns, true);

    lv_obj_set_style_text_font(lv_msgbox_get_close_btn(mbox1), &lv_font_montserrat_20, 0);  

    lv_obj_add_event_cb(mbox1, event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(mbox1);
}