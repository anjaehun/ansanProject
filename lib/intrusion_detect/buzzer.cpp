#include "buzzer.h"
#include <Arduino.h>

static const BuzzerPins buzzerPins = {8, 1000}; // 부저 핀 8, 주파수 1000Hz


void Buzzer_setup() {
    pinMode(buzzerPins.buzzer, OUTPUT); // 부저 핀 설정
    digitalWrite(buzzerPins.buzzer, LOW); // 초기 상태 LOW
}

void Buzzer_on() {
    tone(buzzerPins.buzzer, buzzerPins.frequency); // 부저 켜기,  주파수 설정
}

void Buzzer_off() {
    noTone(buzzerPins.buzzer); // 부저 끄기
}