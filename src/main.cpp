#include <Arduino.h>


// sys Lib
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Arduino Lib
#include <MsTimer2.h>
#include <TimerOne.h>

#include <TM1637Display.h>
#define CLK  10
#define DIO  6
TM1637Display seg7(CLK, DIO);

// My Lib
#include <My_Arduino_VALUE_Lib_V1_0.h>
#include <My_Arduino_GPIO_Lib_V1_8.h>

#define I2C_IF    6
#include <My_Arduino_LIQCRY_LCD_Lib_V1_5.h>

#define Arduino_Mode  1
#define HW_Uart_mode  2
#define Arduino_i2c_Char_LCD  3 
extern int out_dev_set_mode;
#include <My_MCU_Printf_Lib_V2_8.h>

enum {
  sw1 = 2,
  sw2,
  sw3
}sw_pin;

uint8_t mode_cnt = 1;

// PRJ Lib
#include "app.h" 


void setup() {  
  // gpio init
  pinMode(sw1, INPUT_PULLUP);
  pinMode(sw2, INPUT_PULLUP);
  pinMode(sw3, INPUT_PULLUP);

  // uart
  Serial.begin(115200);
  out_dev_set_mode = HW_Uart_IF_Mode;

  // lcd init
  lcd.backlight();
  lcd_init();
  i2c_scan_id();   // 임시: LCD I2C 주소 확인용
  print_xy_str(0, 0, (char *)"Hello Arduino!");  // (x열, y행, 문자열)
  print_xy_str(0, 1, (char *)"LCD Test OK");

  //tm1637 init
  seg7.setBrightness(7); //0 -7 밝기설정
  seg7.showNumberDec(ct->cnt16);   // 숫자 표시 테스트
  
 //time2 init
 MsTimer2::set(200, tim2_irq);
 MsTimer2::start();

 //timer 1 init
 Timer1.initialize(1000); // 1ms
 Timer1.attachInterrupt(tim1_irq);

}

void loop() {
  // put your main code here, to run repeatedly:
  key = bit_key();
  if(fg -> key_flag == 1) key_chk();

  // 카운트 증가는 tim2_irq()에서 처리 (200ms마다)

  noInterrupts();                 // 인터럽트가 값 바꾸는 중에 읽지 않도록
  uint16_t dis = ct -> cnt16;
  interrupts();
  seg7.showNumberDec(dis);
}
