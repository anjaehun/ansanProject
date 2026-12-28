
/*
  2023, 12, 26
  송명규
  010-2402-4398
  mgsong@hanmail.net 

  V1.0 == 2023, 11, 23 = 최초작성, SSD1306 + GFX 사용
  V1.2 == 2024, 06, 19 = Test 함수 추가 및 초기화 람수 보강
 */

#ifndef __MY_Arduino_SSD1306_LIB__
#define __MY_Arduino_SSD1306_LIB__

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
//#include <EURK_Arduino.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET -1        // Wemos TTGO ESP8266 with 0.91 Inch OLED version A type
#define SCREEN_ADDRESS 0x3C  //< See datasheet for Address; 0x3C for 128x64, 0x3D for 128x32
//Adafruit_SSD1306 OLED(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//Adafruit_SSD1306 display(OLED_RESET) ; // 디스플레이 오브젝트 생성

// 2025, 08, 29 == AIOT 6기
Adafruit_SSD1306 display(128, 64, &Wire, -1); // 디스플레이 오브젝트 생성 수정본

void SSD1306_LIB_OLED_init()
{
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
   {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
   } 
  delay(2000); // Pause for 2 seconds
  
  display.clearDisplay();  
  display.setTextSize(1);             // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text  
  display.setCursor(0,0); 
}

void OLED_test()
{
  display.setCursor(0,12); 
  display.setTextSize(1);// max 8 
  display.println("Hello, world!");
  display.display();    
}



void move_test()
{
  // Text 사이즈를 1로 해놓고 move_test() 함수를 호출하세요..
  display.setTextSize(1);// max 8 
  // 화면 글씨 이동
  display.startscrollright(0x00, 0x0F);
  delay(2000);
  display.stopscroll();
  delay(1000);
  display.startscrollleft(0x00, 0x0F);
  delay(2000);
  display.stopscroll();
  delay(1000);
  display.startscrolldiagright(0x00, 0x07);
  delay(2000);
  display.startscrolldiagleft(0x00, 0x07);
  delay(2000);
  display.stopscroll();
  delay(1000);
  display.display(); 
}

#endif