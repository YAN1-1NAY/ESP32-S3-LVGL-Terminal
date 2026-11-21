#include "mainPage.h"
#include "putPackagePage.h"
#include "getPackagePage.h"
#include "wifiPage.h"
#include "HttpUtils.h"



//声明自己导入的中文黑体字体（heiti_26.c 由 lv_font_conv 生成）
LV_FONT_DECLARE(heiti_26);

//===================  分页器  ===========================
void mainPageInit()
{
    /*Create a Tab view object*/
    lv_obj_t * tabview;
    //创建一个tabview对象,并设置它的方向为左,高度为80,指定主对象为活动屏幕
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 80);
    //设置tabview的背景颜色为红色
    lv_obj_set_style_bg_color(tabview, lv_palette_lighten(LV_PALETTE_RED, 2), 0);
    //获取tabview的tab按钮对象
    lv_obj_t * tab_btns = lv_tabview_get_tab_btns(tabview);
    //设置tab按钮的背景颜色为灰色
    lv_obj_set_style_bg_color(tab_btns, lv_palette_darken(LV_PALETTE_GREY, 3), 0);
    //设置tab按钮的文本颜色为灰色
    lv_obj_set_style_text_color(tab_btns, lv_palette_lighten(LV_PALETTE_GREY, 5), 0);
    //设置tab按钮的边框为右
    lv_obj_set_style_border_side(tab_btns, LV_BORDER_SIDE_RIGHT, LV_PART_ITEMS | LV_STATE_CHECKED);
    //给tab按钮设置中文字体，否则"放"/"取"两个字显示不出来
  //  lv_obj_set_style_text_font(tab_btns, &heiti_26, LV_PART_ITEMS | LV_STATE_CHECKED);
  //  lv_obj_set_style_text_font(tab_btns, &heiti_26, LV_PART_ITEMS);

    /*Add 3 tabs (the tabs are page (lv_page) and can be scrolled*/
    lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "放件");
    lv_obj_t * tab2 = lv_tabview_add_tab(tabview, "取件");
    lv_obj_t * tab3 = lv_tabview_add_tab(tabview, "设置");


    lv_obj_set_style_bg_color(tab2, lv_palette_lighten(LV_PALETTE_AMBER, 3), 0);
    lv_obj_set_style_bg_opa(tab2, LV_OPA_COVER, 0);

    /*Add content to the tabs*/
    lv_obj_t * label = lv_label_create(tab1);
    lv_label_set_text(label, "请输入手机号");
    //提示文字也用中文字体
    lv_obj_set_style_text_font(label, &heiti_26, 0);
/*
    lv_obj_t * btn1 = lv_btn_create(tab2);
    label =lv_label_create(btn1);
    lv_label_set_text(label, "请输入取件码");
*/
    lv_obj_t * label1 = lv_label_create(tab2);
    lv_label_set_text(label1, "请输入验证码");
    lv_obj_set_style_text_font(label1, &heiti_26, 0);

    //put 页和 get 页各自创建自己的输入框和键盘矩阵，两者互不互通
    putPackagePageInit(tab1);
    getPackagePageInit(tab2);
    //设置页：配置WiFi用户名和密码
    wifiPageInit(tab3);

    //设置tabview的可滚动属性为false
    lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);
}



lv_obj_t * timeLabel;
time_t currentTime=0;

String timeToString(time_t time){
    struct tm * timeInfo = localtime(&time);
    char buffer[16];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeInfo);
    return String(buffer);
}

//定时器回调函数
static void updateTimeLable(lv_timer_t * timer){
    currentTime =time(NULL);//获取当前时间戳
    String timeStr = timeToString(currentTime);
    lv_label_set_text(timeLabel, timeStr.c_str());
}

void TimeLabel(){
    //1.创建一个标签对象用来显示时间
    timeLabel = lv_label_create(lv_scr_act());
    lv_obj_set_style_text_font(timeLabel, &lv_font_montserrat_14, 0);
    lv_obj_align(timeLabel, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_label_set_text(timeLabel, "loading...");

    //2.获取拼多多时间
    currentTime = getPddTime()+8*60*60;
    struct timeval tv={.tv_sec=currentTime,.tv_usec=0};
    settimeofday(&tv,NULL);//第二个参数：时区信息(传NULL表示不设置时区)
    //3.拼多多时间转换为字符串
    String timeStr = timeToString(currentTime);
    lv_label_set_text(timeLabel, timeStr.c_str());
    //4.创建一个定时器，每1秒调用一次updateTimeLable函数
    lv_timer_create(updateTimeLable, 1000, NULL);
}