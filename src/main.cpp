#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>
#include <SoftwareSerial.h>
#include <Servo.h>
// 아두이노 연결 
SoftwareSerial piSerial(12, 11);  // RX, TX
// 모터 라이브러리 
Servo servo;  
 
// ── 핀 ──
// led 
const int LED_RED    = 4;
const int LED_YELLOW = 5;
const int LED_GREEN  = 6; // 
// 능동 부저 
const int BUZ        = 8;   
// 서보 모터 
const int SERVO      = 2;   
// 초음파센서 
const int echo       = 7; 
const int trig       = 9; 

// 리듬: {켜짐, 꺼짐, 켜짐, 꺼짐, ...} (ms)
const unsigned int RHYTHM[] = {
  70, 50,  70, 50,  150, 250,               // 빠바밤
  70, 50,  70, 50,  150, 250,               // 빠바밤
  60, 40,  60, 40,  60, 40,  60, 40,  200, 400  // 빠바바바밤
};
const int RHYTHM_LEN = sizeof(RHYTHM) / sizeof(RHYTHM[0]);

// ── 신호 시간(ms) ──
const unsigned long GREEN_MS  = 20000;
const unsigned long YELLOW_MS = 1000;
const unsigned long RED_MS    = 20000;

// ── 초음파 센서 -- 
const unsigned long SENSOR_INTERVAL = 200;  // 0.2초마다 측정
unsigned long lastSensor = 0;
float distanceCm = -1;

// 요거는 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2); 

  // 라즈베리파이 제어 모드 여부
bool piControlYn = false; 

enum State { GREEN, YELLOW, RED };
State state = GREEN;
unsigned long stateStart = 0;

unsigned long lastBeep = 0;
bool buzOn = false;

void setLights(bool r, bool y, bool g) {
  digitalWrite(LED_RED,    r);
  digitalWrite(LED_YELLOW, y);
  digitalWrite(LED_GREEN,  g);
}

// lcd 설정 
void lcdPrint(char* text,char* walkOrStop) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(text);
    lcd.setCursor(0, 1);
    lcd.print(walkOrStop);
}
//
void enterState(State s) {
  state = s;
  stateStart = millis();
  buzOn = false;
  digitalWrite(BUZ, LOW);

  switch (s) {
    case GREEN:  
        setLights(0, 0, 1); 
        // led 설정 
        lcdPrint("GREEN LIGHT","walk"); 
        break;
    case YELLOW: 
        setLights(0, 1, 0); 
        lcdPrint("YELLO LIGHT","stop"); 
        break;
    case RED:    
        setLights(1, 0, 0); 
        lcdPrint("RED LIGHT","stop"); 
        break;
  }
}


// 파이에서 온 명령 받아서 출력만
void handleCommand() {
  if (!piSerial.available()) return;  
  String cmd = piSerial.readStringUntil('\n');
  cmd.trim();
  if (cmd.length() == 0) return;
  
  
  if(cmd == "Start"){
    piControlYn = true;   
    enterState(GREEN);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("control mode");
    lcd.setCursor(0, 1);
    lcd.print(cmd);
  }

  if(cmd == "Stop"){
    piControlYn = true;   
    enterState(RED);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("control mode");
    lcd.setCursor(0, 1);
    lcd.print(cmd);
  }

  if(cmd == "Auto"){
    
    piControlYn = false;
    enterState(GREEN);
  }

  Serial.print("RX : ");   
  Serial.println(cmd);
}

// 보행자 신호음: 평소엔 느리게, 끝나기 2초 전부터 빠르게
void pedestrianSound(unsigned long elapsed) {
  unsigned long remain   = RED_MS - elapsed;
  unsigned long interval = (remain < 2000) ? 100 : 400;



  if (millis() - lastBeep >= interval) {
    lastBeep = millis();
    buzOn = !buzOn;
    digitalWrite(BUZ, buzOn);
  }
}

void greenSong(unsigned long elapsed) {
  unsigned long remain = GREEN_MS - elapsed;  
  // 끝나기 2초 전: 빠른 경고음
  if (remain < 2000) {
    digitalWrite(BUZ, (elapsed / 100) % 2 == 0);
    return;
  }



  // 리듬 한 바퀴 길이
  unsigned long cycle = 0;
  for (int i = 0; i < RHYTHM_LEN; i++) cycle += RHYTHM[i];

  // 지금이 리듬의 몇 번째 칸인지 찾아서 짝수 칸이면 켜기
  unsigned long t = elapsed % cycle;
  for (int i = 0; i < RHYTHM_LEN; i++) {
    if (t < RHYTHM[i]) {
      digitalWrite(BUZ, i % 2 == 0);
      return;
    }
    t -= RHYTHM[i];
  }
}

// ★ 수정: 초음파 측정 함수로 분리 (트리거 10µs, 최대 30ms만 대기)
float readDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long duration = pulseIn(echo, HIGH, 30000UL); // 최대 30ms (약 5m)
  if (duration == 0) return -1;                         // 측정 실패
  return duration * 0.034 / 2;                          // cm
}

void setup() {
  Serial.begin(9600);      // PC 시리얼 모니터용
  piSerial.begin(9600);    // 파이 통신용  

  // 수정: LCD 초기화를 enterState보다 먼저
  lcd.init();
  lcd.backlight();

  // pin   
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZ, OUTPUT);
  pinMode(trig, OUTPUT);   
  pinMode(echo, INPUT);    

  servo.attach(SERVO);

  enterState(GREEN);
}

void loop() {
  unsigned long elapsed = millis() - stateStart;
  // 신호등 
  if(!piControlYn) { 
    switch (state) {
        case GREEN:
        
        if (elapsed >= GREEN_MS) enterState(YELLOW);
        else greenSong(elapsed);
        servo.write(0);
        break;

        case YELLOW:
        if (elapsed >= YELLOW_MS) enterState(RED);
        break;

        case RED:
        servo.write(90);
        if (elapsed >= RED_MS) enterState(GREEN);
        else pedestrianSound(elapsed);
       
        break;
    }
  } 

  handleCommand(); 


  // 초음파 센서 
 if (millis() - lastSensor >= SENSOR_INTERVAL) {
    lastSensor = millis();
    distanceCm = readDistance();
    // Serial.print("Distance: ");
    // Serial.print(distanceCm);
    // Serial.println(" cm");
  } 

}