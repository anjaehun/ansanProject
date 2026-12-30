#include <Arduino.h>
#include "rain_rack.h"

#include "sensor.h"
#include "motor.h"
#include "buzzer.h"
#include "lcd.h"

const float MAX_DISTANCE = 10.0; // 최대 거리 설정

volatile bool pushButton = false;

unsigned long changeRack_ms = 0;
bool changeRack = false;
bool active = true;
bool intrusion_stop = false;

void setup() {
    init_sen();
    Sensor_setup();
    Buzzer_setup();
    Motor_Setup();
    Lcd_setup();
    time_update();
}

void loop() {
    static float lastDistance = 0;
    float distance = measureDistance();
    static bool buzzer_on = false;
    

    if (distance < 0) return;          // 측정값이 없으면 이전 상태 유지

    Lcd_showDistance(distance);        // LCD 표시
     
    //Motor_Swing()
    if (!intrusion_stop) {
        
        if(distance >=0)
        {
            lastDistance = distance; 
            Lcd_showDistance(distance);        // LCD 표시
        }
        if(lastDistance >= 0 && lastDistance <= MAX_DISTANCE) {    // 100cm 이내
            Buzzer_on();
            if (!buzzer_on) {
                Serial.println("0");
            }
            buzzer_on = true;
        } else {                         // 100cm 초과
            Buzzer_off();        
            buzzer_on = false;
        // Motor_Swing();
        }
    
        if (!buzzer_on) {
            Motor_Swing();
        }
    }
    
    time_update();
    waterSensor();
    buttonPush();
    recvSerial();
    lcd_dis();
    detach();
    //Serial.println(active);
}