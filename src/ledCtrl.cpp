#include "ledCtrl.h"

// 定义 LED 数组（头文件中仅声明为 extern）
CRGB leds[NUM_LEDS];

void ledInit() {
    FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);  // GRB ordering is typical
}

void ledLoop(int time) {
    //set the first red green blue color
    leds[0] = CRGB(128, 0, 128);
    FastLED.show();
    delay(time);
    leds[0] = CRGB(200, 0, 200);
    FastLED.show();
    delay(time);

    leds[0] = CRGB(255, 0, 255);
    FastLED.show();
    delay(time);
}