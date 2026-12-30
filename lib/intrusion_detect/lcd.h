#ifndef LCD_H
#define LCD_H
#include <Arduino.h>
#include <time.h>

void Lcd_showDistance(float distance); // 거리 표시
void Lcd_setup(); // LCD 초기화
void time_setup(); // 시간 초기화
void time_update();
#endif