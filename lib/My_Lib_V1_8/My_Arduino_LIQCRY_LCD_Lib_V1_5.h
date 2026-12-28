
/*
  2023, 05, 16
  송명규
  010-2402-4398
  mgsong@hanmail.net 

  V1.0 == 2023, 05, 16 = 최초작성
  V1.2 == 2023, 11, 28 = 기능함수 추가 ==더조은컴퓨터학원 에서
  V1.3 == 2024, 05, 30 = 기능 추가 = LCD 초기화,  LCD test 함수 수정
  V1.4 == 2025, 12, 05 = I2C SCAN Func 추가 = AIOT 7기 
*/

#ifndef __MY_Arduino_Liq_LCD_LIB__
#define __MY_Arduino_Liq_LCD_LIB__



#if I2C_IF
   // I2C IF
   #include <Wire.h>
   #include <LiquidCrystal_I2C.h>
   LiquidCrystal_I2C  lcd(0x27, 16, 2); // 20, 4
#elif Parallel_IF
   // 병령타입 IF
   #include <LiquidCrystal.h>
   #if IF_8Bit 
      //LiquidCrystal lcd(rs, enable, d0, d1, d2, d3, d4, d5, d6, d7)
      LiquidCrystal lcd(10, 11, 2,3,4,5,6,7,8,9); 
   #elif IF_4Bit
      //LiquidCrystal lcd(rs, enable, d4, d5, d6, d7)
      LiquidCrystal lcd(10, 11, 6, 7, 8, 9);
   #endif
#endif


#define back_LED_ON   lcd.backlight()
#define back_LED_OFF  lcd.noBacklight()

#define __cursor_ON__   lcd.cursor()
#define __cursor_OFF__  lcd.noCursor()

#define Dis_ON      lcd.display()
#define Dis_OFF     lcd.noDisplay()

#define Cursor_ON   lcd.blink()
#define Cursor_OFF  lcd.noBlink() 

#define LCD_All_CLr lcd.clear() 
#define LCD_Home    lcd.home()

#define char_RR_Dis  lcd.leftToRight()
#define char_LF_Dis  lcd.rightToLeft()   




#if I2C_IF
// 2025, 12, 05 추가 = AIOT 7기
void i2c_scan_id()
{   
  int nDevices = 0;
 
  Serial.println("\nI2C Scanner");
  Serial.println("Scanning...");

  for (byte address = 1; address < 127; ++address)
   {
    // The i2c_scanner uses the return value of
    // the Wire.endTransmission to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();

    if (error == 0)
     {
      Serial.print("I2C device found at address 0x");
      if (address < 16) 
      {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println("  !");

      ++nDevices;
    } 
    else if (error == 4) 
    {
      Serial.print("Unknown error at address 0x");
      if (address < 16) 
      {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }
  }
  if (nDevices == 0) 
  {
    Serial.println("No I2C devices found\n");
  }
  else
   {
    Serial.println("done\n");
   }
  delay(5000); // Wait 5 seconds for next scan
}
#endif


void gotoxy(char x, char y)
{
 // if(y == 1) y = 0;
 // else if(y == 2) y = 1;

  lcd.setCursor(x, y);
}

void one_line_clr(char x, char y)
{
  // max 4 x 20 char type LCD 사용할 수 있음
  lcd.setCursor(0, y);
  for(int i = 0; i<= x; i++)   
    lcd.print(' ');  
}

void set_char_clr(char x, char y)
{
  lcd.setCursor(x, y);
   lcd.print(' ');
}

void print_xy_str(char x, char y, char *buf)
{
   lcd.setCursor(x, y);
   while(*buf != '\0')
   {
     lcd.print(*buf);
     buf++;
   }
}

void lcd_str(char *buf)
{
  while(*buf != '\0')
   {
     lcd.print(*buf);
     buf++;
   }
}

// AIOT6기 추가
void lcd_send(char buf)
{
  lcd.write(buf);
}

void print_xy_char(char x, char y, char buf)
{
  lcd.setCursor(x, y);
   lcd.print(buf);
}

void print_xy_send(char x, char y, char buf)
{
  lcd.setCursor(x, y);
   lcd.write(buf);
}

void lcd_init()
{
#if I2C_IF 
  // 2024, 5, 30 추가 변경   
  lcd.init(); // 2025, 12, 5 수정
  lcd.backlight();
#elif Parallel_IF 
  lcd.begin(20, 4); //16, 2); //일부 제품에 한해 동작함  //begin(); = 구버전-2025,12,4이전, //init() == 구구번전 ;
  lcd.clear();
  lcd.home(); 
#endif  
}

void LF_dis_move(char nb, int busy_d)
{
  for(char i = 0; i <= nb; i++)
   {
    lcd.scrollDisplayLeft();
    delay(busy_d);
   }
}

void RR_dis_move(char nb, int busy_d)
{
  for(char i = 0; i <= nb; i++)
   {
    lcd.scrollDisplayRight();
    delay(busy_d);
   }
}


// 2024, 05, 30 추가 및 변경
void Lcd_Test()
{
  print_xy_str(3,0,"Test 123@#$%");
  print_xy_str(1,1,"Song Moung gyu");
  
  Dis_ON;
  delay(1000);
  Dis_OFF;
  delay(1000);
  Dis_ON;
  delay(1000);
  Dis_OFF;
  delay(1000);
  Dis_ON;
  delay(1000);

  Cursor_ON;
  
   // display rr/LL Move 
  LF_dis_move(7, 200);
  delay(500);
  Cursor_OFF;
  delay(500);

  __cursor_ON__;
  RR_dis_move(7, 200);  
  delay(500);
  __cursor_OFF__;

  //LCD_All_CLr;
  LCD_Home;
}
//=========================================================

// user font
uint8_t buf1[8];

#if User_font 
// 2025, 12, 5 수정 == API 변경됨 = 업그레이드 
void user_font_wr1(uint8_t adr, char dis)
{ 
 if(dis == 0) lcd.createChar(adr, buf1);
 else if (dis == 1) lcd.createChar(adr, ~buf1);
}
#endif

#endif

