#ifndef RAIN_RACK_H 
#define RAIN_RACK_H 

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// extern LiquidCrystal_I2C lcd;
// extern Servo myServo;
extern volatile bool pushButton;
extern bool changeRack;
extern bool active;
extern bool intrusion_stop;
extern unsigned long changeRack_ms;

#define ANGLE_OPEN  90
#define ANGLE_CLOSE 180

#define waterPin A0
#define servoPin 3
#define interruptPin 7
#define buttonPin 2


void waterSensor();

void buttonPush();

void recvSerial();

void servoMoter();

void init_sen();

void button();

void detach();

void lcd_dis();
#endif