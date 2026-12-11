// LedBar.h
#ifndef LED_BAR_H
#define LED_BAR_H

typedef struct {
    int *pins;
    int count;
    int level;
} LED_BAR;

// 초기화 작업 : 전체 핀의 모드 설정, 전체 off
void ledbarInit(int *pins, int count);

// level에 따라 정해진 숫자만큼 led 켜기
void ledbarSet(int level);

// 전체 led off
void ledbarClear();

#endif