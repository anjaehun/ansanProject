#include <Arduino.h>
#include <Wire.h>
#include "rain_rack.h"
#include "buzzer.h"

bool openRack = true;
LiquidCrystal_I2C lcd(0x26, 16, 2);
Servo myServo;

unsigned long buttonms = 0;

void waterSensor() {
    if (!active) return;
    uint16_t val = analogRead(A0);

    if (val <= 100 && !openRack ) {
        servoMoter();
    }
    
    if (val > 100 && openRack ) {
        servoMoter();     
    }
}

void buttonPush() {
    if (!pushButton ) return;
    Serial.println("MODE:MANUAL");
    pushButton = false;      

    servoMoter();
    digitalWrite(interruptPin, HIGH);
    active = false;
    
    
}

void servoMoter() {
    myServo.attach(servoPin);   

    if (openRack) {        
        myServo.write(ANGLE_CLOSE);
        openRack = !openRack;
        Serial.println("2");
        
    } else {
        myServo.write(ANGLE_OPEN);
        openRack = !openRack;
        Serial.println("1");
    }
    changeRack = true;
    changeRack_ms = millis();  
}


void recvSerial() {
    if (Serial.available() > 0) {
        String receivedString = Serial.readStringUntil('\n');
        receivedString.trim();

        if (receivedString == "1") {
            active = true;
        }
        else if (receivedString == "2") {
            active = false;
        }
        else if (receivedString == "status") {
            if (active && openRack) {
                Serial.println("1");
            }
            else if (active && !openRack) {
                Serial.println("2");
            }
            else if (!active && openRack) {
                Serial.println("3");
            }
            else if (active && !openRack) {
                Serial.println("4");
            }
        }
        else if (receivedString == "MODE:AUTO") {
            active = true;
        }
        else if (receivedString == "MODE:MANUAL") {
            active = false;
        }
        else if (receivedString == "OPEN") {
            openRack = true;
            servoMoter();
        }
        else if (receivedString == "CLOSE") {
            openRack = false;
            servoMoter();
        }
        else if (receivedString == "MODE:OFF") {
            intrusion_stop = true;
            Buzzer_off();
        }
        else if (receivedString == "MODE:ON") {
            intrusion_stop = false;
        }
    }
}


void init_sen() {
    Serial.begin(115200);
    pinMode(buttonPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(buttonPin),button, FALLING);    
    
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0,0);
    lcd.print("Rack : ");
    lcd.setCursor(0,1);
    lcd.print("OPEN");
    
    myServo.attach(servoPin);
    myServo.write(ANGLE_OPEN);
}

void button() {
    if (millis() - buttonms < 200) return;
    pushButton = true;
    buttonms = millis();
}

void detach() {
    if (changeRack && millis() - changeRack_ms > 1000) {
        myServo.detach();
        changeRack = false;
        
    }
}

void lcd_dis() {
    
    if (changeRack) {
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Rack : ");
        lcd.setCursor(0,1);

        if (openRack){        
            lcd.print("OPEN");
        } else {
            lcd.print("CLOSE");
        }
    }
}