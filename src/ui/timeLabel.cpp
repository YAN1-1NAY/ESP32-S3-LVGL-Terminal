#include "timeLabel.h"
#include "timeService.h"

static lv_obj_t * g_timeLabel = NULL;

//每秒刷新一次时间显示
static void timeLabelUpdate(lv_timer_t * timer)
{
    char buf[32];
    timeGetString(buf, sizeof(buf));
    lv_label_set_text(g_timeLabel, buf);
}

void timeLabelInit()
{
    //用label控件显示时间
    g_timeLabel = lv_label_create(lv_scr_act());
    //时间全是数字和符号，用Montserrat；heiti_26里没有冒号字形
    lv_obj_set_style_text_font(g_timeLabel, &lv_font_montserrat_20, 0);
    lv_obj_align(g_timeLabel, LV_ALIGN_TOP_RIGHT, -10, 8);

    timeLabelUpdate(NULL);                    //先显示一次，避免空标签
    lv_timer_create(timeLabelUpdate, 1000, NULL); //每秒刷新
}
