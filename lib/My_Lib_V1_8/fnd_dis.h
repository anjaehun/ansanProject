

#ifndef __FND_DIS__
#define __FND_DIS__

// fnd font data
// K-공통
const unsigned char fnd_font[] =
{
   // 0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   H,   L,   E,   o,   P,  F,
   0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x27,0x7f,0x6f,0x76,0x38,0x79,0x5c,0x73,0x71,
   // C,    d,    A,    u,    T,    r,    b,    n,  -  , blk,
   0x39, 0x5e, 0x77, 0x1c, 0x44, 0x50, 0x7c, 0x54, 0x40, 0x00
};

// fnd E-Font maseg display
enum E_Font
{
  O = 0x0d,   //o display
  F = 0x0f,    // F display
  H = 0x0a,    // H   "
  L = 0x0b,    // L   "
  E = 0x0c,    // E   "
  P = 0x0e,    // P   "
  C = 0x10,    // C   "
  D = 0x11,    // d   "
  A = 0x12,    // A   "
  U = 0x13,    // u   "
  T = 0x14,    // t   "
  R = 0x15,    // r   "
  B = 0x16,    // b   "
  n = 0x17,    // n   "
  _ = 0x18,    // -   == AIOT6기 추가
  BLK = 0x19   // fnd blk display == K-Com
}E_font;

enum pin_map{ // pin_map = 열거형 이름정의 + 열거형 변수 선언을 동시에 함 
  x1000 = 10, // 
  x100  = 11, // 
  x10   = 12, // 
  x1    = 13  // A0
}fnd_en_pin; // pin = 열거형 변수명 = main 에서 열거형 변수 선언 안 해도 됨
//pin_map = x1000;

struct FND_PIN_MAP{
  const char Fnd_A;  
  const char Fnd_B;
  const char Fnd_C;
  const char Fnd_D;
  const char Fnd_E;
  const char Fnd_F;
  const char Fnd_G;
  const char Fnd_Dp;  
}Fnd_Pin_Map = {15, 16, 4, 5, 6, 7, 8, 9};
struct FND_PIN_MAP *Fnd_Pin = &Fnd_Pin_Map;

void fnd_d_out(unsigned char data)
{
 d_out(Fnd_Pin -> Fnd_A, data%2);     // bit 0 = lsb
 d_out(Fnd_Pin -> Fnd_B, data/2%2);   // bit 1 
 d_out(Fnd_Pin -> Fnd_C, data/4%2);   // bit 2 
 d_out(Fnd_Pin -> Fnd_D, data/8%2);   // bit 3 
 d_out(Fnd_Pin -> Fnd_E, data/16%2);  // bit 4  
 d_out(Fnd_Pin -> Fnd_F, data/32%2);  // bit 5
 d_out(Fnd_Pin -> Fnd_G, data/64%2);  // bit 6
 d_out(Fnd_Pin -> Fnd_Dp, data/128%2); // bit 7 = msb
}

// 변수선언 
extern struct FND_V {
  char Scan; // 자리수 값 카운터 = 0b00010000;
  int  Fnd_Loop;
  char Dp_595_Digit;
}Fnd_Value = {0, 0, 0};
struct FND_V *Seg_V =  &Fnd_Value;

struct FLAG
{
  char Tg_Flag;  
  char Dp_X1000_Flag;
  char Dp_X100_Flag;
  char Dp_X10_Flag;
  char Dp_X1_Flag;
  char Dp_Flag;
}Flag_sts = {0,0,0,0,0,3};

 #if GPIO_IF // 병렬IF
   #if Digit_4
     #if En_Font_Dis // 영문 포트냐
       void fnd_dis_en_font(char e_font1, char e_font2, char e_font3, char e_font4)    
     #elif Fnd_Led_Dis // FND + LED
       #define led_scan_pin  14  // 2024, 12, 17추가 = AIoT 1기 = LED VCC Pin
       void fnd_led_dis(uint16_t d_buf, uint8_t led_buf) // 2024, 12, 17추가 
     #elif Fnd_Dis   // FND 단독표시
       void fnd_dis(uint16_t d_buf)        
     #endif
       {
         #if Fnd_Led_Dis
           Seg_V -> Scan = ((*Seg_V).Scan > 5) ?  1  : Seg_V -> Scan +1;   
         #else
           Seg_V -> Scan = ((*Seg_V).Scan > 4) ?  1  : Seg_V -> Scan +1;  
         #endif
         

         switch((*Seg_V).Scan)
         {
           case 1:
                  // x1000 Display
                  #if Fnd_Led_Dis
                    d_out(led_scan_pin, OFF);
                  #else
                    d_out(x1, OFF);
                  #endif 
                  
                  #if En_Font_Dis
                    fnd_d_out(~fnd_font[e_font1]);
                  #else
                    if(Flag_sts.Dp_X1000_Flag == 1) fnd_d_out((~fnd_font[d_buf/1000]) & 0x7f); // dp on
                    else fnd_d_out((~fnd_font[d_buf/1000]) | 0x80); // dp off
                  #endif  

                  d_out(x1000, ON);
             break;

           case 2:
                  // x100 Display
                  d_out(x1000, OFF) ;
                  #if En_Font_Dis
                    fnd_d_out(~fnd_font[e_font2]);
                  #else
                    if(Flag_sts.Dp_X100_Flag == 1) fnd_d_out((~fnd_font[d_buf%1000/100]) & 0x7f); //dp on
                    else fnd_d_out((~fnd_font[d_buf%1000/100]) | 0x80); // dp off
                  #endif  
                  d_out(x100, ON);
             break;

           case 3:
                  // x10 Display
                  d_out(x100, OFF) ;
                  #if En_Font_Dis
                    fnd_d_out(~fnd_font[e_font3]);
                  #else   
                    if(Flag_sts.Dp_X10_Flag == 1) fnd_d_out((~fnd_font[d_buf%100/10]) & 0x7f); // dp on             
                    else fnd_d_out((~fnd_font[d_buf%100/10]) | 0x80); // dp off              
                  #endif  
                  d_out(x10, ON);
             break;

           case 4:
                  // x1 Display
                  d_out(x10, OFF) ;
                  #if En_Font_Dis
                    fnd_d_out(~fnd_font[e_font4]);
                  #else
                    if(Flag_sts.Dp_X1_Flag == 1) fnd_d_out((~fnd_font[d_buf%10]) & 0x7f); //dp on
                    else fnd_d_out((~fnd_font[d_buf%10]) | 0x80); //dp off
                  #endif  
                  d_out(x1, ON); 
             break;

          #if Fnd_Led_Dis
           case 5:
                 // LED Display
                 d_out(x1, OFF) ;
                 Led_Byte_Out(~led_buf);
                 d_out(led_scan_pin, ON);  
             break;
          #endif 
         }
       }
   #elif Digit_6
     
   #endif 

  //--------------------------------------------
 #elif FND_595_IF // 시리얼 IF


 #endif

#endif