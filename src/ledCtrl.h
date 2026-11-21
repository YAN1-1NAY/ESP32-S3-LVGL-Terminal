#ifndef LED_CTRL_H
#define LED_CTRL_H

#include <FastLED.h>


#define NUM_LEDS 1
#define LED 2
#define DATA_PIN 48
// Define the array of leds
extern CRGB leds[NUM_LEDS];// 定义 LED 数组，用于存储 LED 状态

void ledInit();
void ledLoop(int time);



#endif
