// LedBar.cpp
#include "Arduino.h"
#include "LedBar.h"

LED_BAR led_bar;

void ledbarInit(int *bar, int count){
    led_bar.pins = bar;
    led_bar.count = count;
    led_bar.level = 0;
    ledbarClear();
};

void ledbarSet(int level){
    level = constrain(level, 0, led_bar.count);
    
    for(int i = 0; i < led_bar.count; i++){
        digitalWrite(led_bar.pins[i], i < level ? HIGH : LOW);
    }
};

void ledbarClear(){
    ledbarSet(0);
};