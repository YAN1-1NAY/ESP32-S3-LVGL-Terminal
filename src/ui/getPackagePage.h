#ifndef GET_PACKAGE_PAGE_H
#define GET_PACKAGE_PAGE_H  
#include <Arduino.h>
#include <lvgl.h>
#include "commonPage.h"
//parent：把本页的控件挂到哪个父对象上（这里传 get 页 tab）
void getPackagePageInit(lv_obj_t * parent);


#endif