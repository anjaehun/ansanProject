
#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

struct UltrasonicPins {

 uint8_t trig; // 출력핀
 uint8_t echo; //입력핀

};



extern const UltrasonicPins triggerEcho;

void Sensor_setup(); // 센서 초기화
float measureDistance(); // 센서 거리 측정






#endif