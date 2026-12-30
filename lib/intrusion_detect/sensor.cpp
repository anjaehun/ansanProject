#include "sensor.h"
#include <Arduino.h>


const  UltrasonicPins triggerEcho = {9,10}; // trig핀 9, echo핀 10

unsigned long interval = 50; // 측정 간격 50ms

void Sensor_setup() { 
    pinMode(triggerEcho.trig, OUTPUT); // trig핀 출력으로 설정
    pinMode(triggerEcho.echo, INPUT); // echo핀 입력으로 설정

    digitalWrite(triggerEcho.trig, LOW); // 초기 상태 LOW

} 

float measureDistance() {
   static unsigned long previousTime = 0;
   unsigned long currentTime =  millis(); 

    if(currentTime - previousTime  < interval) {
      
        return -1;
    }
    previousTime = currentTime;

    digitalWrite(triggerEcho.trig, LOW); // trig핀 LOW로 설정
    delayMicroseconds(2); // 0.000002초 대기(마이크로)
    digitalWrite(triggerEcho.trig, HIGH); // trig핀 HIGH로 설정
    delayMicroseconds(10);
    digitalWrite(triggerEcho.trig, LOW);

    unsigned long duration = pulseIn(triggerEcho.echo, HIGH, 30000); // echo핀에서 HIGH 신호읽고 , 30ms 대기
    if(duration ==0) return -1; // 받지 못하면 -1 반환
    return duration * 0.034 / 2; // 거리 = 속도*시간/2 => cm 단위로 변환

    if(duration > 10) return -1; // 100cm 이상이면 -1 반환
    return duration; 
        
    
}