#include "wifiPage.h"
#include "wifiUtil.h"

//控件指针，连接回调里要用到
static lv_obj_t * ssidTa = NULL;
static lv_obj_t * passTa = NULL;
static lv_obj_t * statusLabel = NULL;
static lv_obj_t * activeTa = NULL;   //当前获得焦点的输入框（键盘往这里输入）

//连接按钮的事件回调
static void connectBtnEvent(lv_event_t * e)
{
    const char * ssid = lv_textarea_get_text(ssidTa);
    const char * pass = lv_textarea_get_text(passTa);

    if (strlen(ssid) == 0) {
        lv_label_set_text(statusLabel, "SSID is empty");
        return;
    }

    //保存凭据到NVS并立即重连
    wifiSetCredential(ssid, pass);

    lv_label_set_text_fmt(statusLabel, "Connecting %s ...", ssid);
    Serial.printf("[WiFi] User set: SSID=%s\n", ssid);
}

//输入框获得焦点时，记录当前激活的输入框
static void textAreaEvent(lv_event_t * e)
{
    activeTa = lv_event_get_target(e);
}

//键盘矩阵事件回调（和放件/取件页同一套写法）
static void btnm_event_handler(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    if (activeTa == NULL) return;
    const char * txt = lv_btnmatrix_get_btn_text(obj, lv_btnmatrix_get_selected_btn(obj));

    if (strcmp(txt, LV_SYMBOL_BACKSPACE) == 0) {
        lv_textarea_del_char(activeTa);
    }
    else if (strcmp(txt, LV_SYMBOL_NEW_LINE) == 0) {
        connectBtnEvent(NULL);
    }
    else {
        lv_textarea_add_text(activeTa, txt);
    }
}

void wifiPageInit(lv_obj_t * parent)
{
    //先读出当前已保存的WiFi凭据，填到输入框里
    char savedSsid[33] = {0};
    char savedPass[65] = {0};
    wifiGetCredential(savedSsid, sizeof(savedSsid), savedPass, sizeof(savedPass));

    //统一用Montserrat字体，全英文显示
    lv_obj_set_style_text_font(parent, &lv_font_montserrat_20, 0);

    //===== SSID =====
    lv_obj_t * ssidLabel = lv_label_create(parent);
    lv_label_set_text(ssidLabel, "WiFi SSID:");
    lv_obj_align(ssidLabel, LV_ALIGN_TOP_LEFT, 10, 5);

    ssidTa = lv_textarea_create(parent);
    lv_textarea_set_one_line(ssidTa, true);
    lv_textarea_set_text(ssidTa, savedSsid);
    lv_obj_set_size(ssidTa, 380, 38);
    lv_obj_align(ssidTa, LV_ALIGN_TOP_LEFT, 10, 25);
    lv_obj_set_style_text_font(ssidTa, &lv_font_montserrat_20, 0);

    //===== Password =====
    lv_obj_t * passLabel = lv_label_create(parent);
    lv_label_set_text(passLabel, "Password:");
    lv_obj_align(passLabel, LV_ALIGN_TOP_LEFT, 10, 68);

    passTa = lv_textarea_create(parent);
    lv_textarea_set_one_line(passTa, true);
    lv_textarea_set_password_mode(passTa, true);
    lv_textarea_set_text(passTa, savedPass);
    lv_obj_set_size(passTa, 380, 38);
    lv_obj_align(passTa, LV_ALIGN_TOP_LEFT, 10, 88);
    lv_obj_set_style_text_font(passTa, &lv_font_montserrat_20, 0);

    //===== Save & Connect 按钮 =====
    lv_obj_t * btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 160, 36);
    lv_obj_align(btn, LV_ALIGN_TOP_LEFT, 10, 132);
    lv_obj_t * btnLabel = lv_label_create(btn);
    lv_label_set_text(btnLabel, "Save & Connect");
    lv_obj_center(btnLabel);
    lv_obj_add_event_cb(btn, connectBtnEvent, LV_EVENT_CLICKED, NULL);

    //===== 状态提示 =====
    statusLabel = lv_label_create(parent);
    lv_label_set_text(statusLabel, "");
    lv_obj_align(statusLabel, LV_ALIGN_TOP_LEFT, 180, 139);

    //===== 数字键盘 =====
    static const char * btnm_map[] = {"1", "2", "3", "\n",
                                      "4", "5", "6", "\n",
                                      "7", "8", "9", "\n",
                                      LV_SYMBOL_BACKSPACE, "0", LV_SYMBOL_NEW_LINE, ""
                                     };

    lv_obj_t * btnm = lv_btnmatrix_create(parent);
    lv_obj_set_size(btnm, 220, 120);
    lv_obj_align(btnm, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_add_event_cb(btnm, btnm_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_clear_flag(btnm, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_set_style_text_font(btnm, &lv_font_montserrat_20, 0);
    lv_btnmatrix_set_map(btnm, btnm_map);

    //默认激活SSID输入框
    activeTa = ssidTa;
    lv_obj_add_state(ssidTa, LV_STATE_FOCUSED);
    lv_obj_add_event_cb(ssidTa, textAreaEvent, LV_EVENT_FOCUSED, NULL);
    lv_obj_add_event_cb(passTa, textAreaEvent, LV_EVENT_FOCUSED, NULL);
}
