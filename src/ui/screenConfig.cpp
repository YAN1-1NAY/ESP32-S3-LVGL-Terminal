#include "screenConfig.h"
//保存 woniu 标签的指针，回调里用它来区分是哪个按钮
static lv_obj_t * g_woniu_label = NULL;
int i=0;

/*Change to your screen resolution*/
static const uint16_t screenWidth  = 480;
static const uint16_t screenHeight = 320;

//初始化TFT_eSPI
TFT_eSPI tft = TFT_eSPI(TFT_HEIGHT,TFT_WIDTH);
//初始化触摸屏
TAMC_GT911 tp=TAMC_GT911(TOUCH_SDA,TOUCH_SCL,TOUCH_INT,TOUCH_RST,screenWidth,screenHeight);

//初始化LVGL
static lv_disp_draw_buf_t draw_buf;
//初始化LVGL的缓冲区
static lv_color_t buf[ screenWidth * screenHeight / 10 ];//缓冲区大小为屏幕分辨率的1/10

/* Display flushing */
void my_disp_flush( lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p )
{
    uint32_t w = ( area->x2 - area->x1 + 1 );
    uint32_t h = ( area->y2 - area->y1 + 1 );

    tft.startWrite();
    tft.setAddrWindow( area->x1, area->y1, w, h );
    tft.pushColors( ( uint16_t * )&color_p->full, w * h, true );
    tft.endWrite();

    lv_disp_flush_ready( disp_drv );
}

/*Read the touchpad*/
void my_touchpad_read( lv_indev_drv_t * indev_drv, lv_indev_data_t * data )
{
    tp.read();
    if (tp.isTouched){
        data->state = LV_INDEV_STATE_PR;
        data->point.x = tp.points[0].x;
        data->point.y = tp.points[0].y;
    }
    else{
        data->state = LV_INDEV_STATE_REL;
    }

}





void screenInit(){
    tft.begin();
    tft.setRotation( 3 ); /* Landscape orientation, flipped */

    tp.begin();
    tp.setRotation(ROTATION_LEFT);


    lv_init();
    lv_disp_draw_buf_init( &draw_buf, buf, NULL, screenWidth * screenHeight / 10 );

    /*Initialize the display*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init( &disp_drv );
    /*Change the following line to your display resolution*/
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register( &disp_drv );

    /*Initialize the (dummy) input device driver*/
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init( &indev_drv );
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register( &indev_drv );



}



void screenLoop(){
    lv_timer_handler(); 
}
