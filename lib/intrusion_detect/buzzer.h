

#ifndef BUZZER_H
#define BUZZER_H
#include <Arduino.h>

struct BuzzerPins {

 uint8_t buzzer; // 출력핀
 uint16_t frequency; // 주파수

};

void Buzzer_setup(); // 부저 초기화
void Buzzer_on(); // 부저 켜기
void Buzzer_off(); // 부저 끄기

#endif