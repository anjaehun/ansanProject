#include <Arduino.h>
#include <Servo.h>
#include "motor.h"

static Servo servo; // 서보 모터 객체 생성
static const int ServoPin = 6; // 모터 핀 6

static const int Min_Angle = 0; // 모터 최소 각
static int Mid_Angle = 30;
static const int Max_Angle = 180; // 모터 최대 각
const unsigned long MOTOR_INTERVAL = 1000;  // 2초

void Motor_Setup()
{

    servo.attach(ServoPin); // 모터 핀 설정
    servo.write(Min_Angle); // 모터 최소 각도로 이동

}

void Motor_Move(int angle)
{
    servo.write(constrain(angle, Min_Angle, Max_Angle)); // 모터를 지정된 각도로 이동, constrain (값, 최솟값, 최댓값) 설정
}

// 조건에 따라 각도 변화
void Motor_Swing() {
     static unsigned long previousTime = -1;
     static bool isOpen = true;
     static int Angle = 0;
    
    if (millis() - previousTime >= MOTOR_INTERVAL) {  // 2초 지났으면
        previousTime = millis();
        // isOpen = !isOpen;                  // 상태 뒤집기
        // Motor_Move(isOpen ? Max_Angle : Min_Angle);       // 180도 <-> 0도
        if (isOpen) {
            Angle = Angle + Mid_Angle;
        } else {
            Angle = Angle - Mid_Angle;
        }

        if (Angle == 0 || Angle == 180) {
            isOpen = !isOpen;
        }
        Motor_Move(Angle);
    }

    //  while(1){
    //     if(Min_Angle ==0)Motor_Move(180);
    //     if(Max_Angle ==180)Motor_Move(0);
        
    
}

