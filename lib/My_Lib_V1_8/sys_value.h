

/*
  // Test용 입니다.
  // V1.0 == 2026, 03, 10  == 최초 작성 == Test 용
   
*/


#ifndef __SYS__
#define __SYS__


// Sys Lib
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Arduino Lib
#include <MsTimer2.h>


// My Lib
#include <My_Arduino_GPIO_Lib_V1_8.h>
#include <My_LCD_User_Font_Lib_V1_4.h>
#include <My_Arduino_LiqCry_I2C_LCD_Lib_V1_4.h>

// SSD1306
//#include <Adadruit_GFX.h>
#include <My_Arduino_SSD1306_LIb_V1_2.h>


 #define Arduino_Mode  1
 #define HW_Uart_mode  2
 #define Arduino_i2c_Char_LCD 3
 #define SSD1306_I2C_OLED 4
 extern int out_dev_set_mode;  //HW_Uart_IF_Mode
#include <My_MCU_Printf_Lib_V2_6.h>

// Prj Lib


struct _CNT_
{
  uint16_t cnt16;
  uint8_t  cnt8;
  uint16_t t_loop;
  uint8_t  sec;
  uint8_t  min;
  uint8_t  hour;

  uint16_t t300_loop;
  uint16_t t500_loop;
  uint16_t t700_loop;
  uint16_t t1000_loop;
}cnt = {1234, 0, 0, 0, 35, 0, 0,0,0,0};
struct _CNT_ *ct = &cnt;

_CNT_  cnt1 = {5678, 0, 0, 0, 15};
_CNT_ *tm = &cnt1;


typedef struct
{
  uint8_t t1_flag : 2;
  uint8_t t2_flag :1;
  uint8_t run_flag:2;
  uint8_t tm_flag:1;
  uint16_t ok_flag : 4;
  uint16_t smg_flag: 2;

  uint8_t t300_flag: 2;
  uint8_t t500_flag: 1;
  uint8_t t700_flag: 3;
  uint8_t t1000_flag: 2;
  uint8_t key_flag : 1;  
}__FLAG__;

__FLAG__  flag = {
                   .t1_flag = 3,
                   .t2_flag = 0,
                   .run_flag = 0,
                   .tm_flag = 0,
                   .ok_flag = 8,
                   .smg_flag = 0,
                   .t300_flag = 3,
                   .t500_flag = 0,
                   .t700_flag = 6,
                   .t1000_flag = 2,
                   .key_flag = 0
                 };
__FLAG__  *fg = &flag;

__FLAG__ flag1 = {0,0,0,1};
__FLAG__ *fg1 = &flag1;


char d_buf[50];


#endif