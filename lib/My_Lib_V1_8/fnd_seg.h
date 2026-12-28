
// V1.0 = 2026, 10, 15일 == 최초 작성 == AIOT 12기


#ifndef __FND_SEG__
#define __FND_SEG__

// 동작모드 설정
#define GPIO_IF  1
//#define FND_595_IF // 시리얼 IF

// run Mode
//#define en_font 1
#define fnd_led  1
//#define fnd  2

//1. pin Map
enum en_pin_map{
        x1000 = 14,
        x100 = 15,
        x10 = 16,
        x1 = 17  
}fnd_en_pin;

//2. fnd pin define
struct __FND_PIN_Map__
{
  const char fnd_a;
  const char fnd_b;
  const char fnd_c;
  const char fnd_d;
  const char fnd_e;
  const char fnd_f;
  const char fnd_g;
  const char fnd_dp;
}fnd_pin = {8,9,10,11,4,5,6,7};
struct __FND_PIN_Map__ *fpin = &fnd_pin;


void fnd_out(unsigned char data)
{
  d_out(fpin -> fnd_a, data%2);       // Bit 0 == lsb
  d_out(fpin -> fnd_b, data/2%2);
  d_out(fpin -> fnd_c, data/4%2);
  d_out(fpin -> fnd_d, data/8%2);
  d_out(fpin -> fnd_e, data/16%2);
  d_out(fpin -> fnd_f, data/32%2);
  d_out(fpin -> fnd_g, data/64%2);
  d_out(fpin -> fnd_dp, data/128%2); // Bit 7 = msb
}

//3. 변수선언
struct fnd_v{
  uint8_t scan;
  int fnd_loop;
  char dp_595_digit;
}fnd_value = {0, 0, 0};
struct fnd_v  *seg7 = &fnd_value;

struct __FND__
{
  uint8_t  tg_flag : 2;
  uint8_t  dp_x1000_flag : 3;
  uint8_t  dp_x100_flag : 1;
  uint8_t  dp_x10_flag  : 1;
  uint8_t  dp_x1_flag : 5;
  uint16_t dp_flag : 1;
}fgk = {0,0,0,0,0,0};
__FND__ *fnd_fg = &fgk; 


#if GPIO_IF // 병렬IF
#if en_font
  void fnd_en_font(char e_font1, char e_font2, char e_font3, char e_font4)
#elif fnd_led
  void fnd_led_dis(uint16_t d_buf, uint8_t led_buf)
  #define led_en  12
#elif fnd
  void fnd_dis(uint16_t d_buf)
#endif
{
 #if fnd_led
  seg7 -> scan = ((*seg7).scan > 5) ? 1 : seg7 -> scan + 1;
 #elif fnd || en_font
 //seg7 -> scan = ((*seg7).scan > 4) ? 1 : seg7 -> scan + 1;
 (seg7 -> scan > 4) ? seg7 -> scan = 1 : seg7 -> scan++; 
 #endif
 
  switch(seg7 -> scan) 
   {
    case 1:
            // x1000 dis
            #if fnd_led
              d_out(led_en, 0);
            #else fnd
              d_out(x1, 0);
            #endif

            #if en_font
              fnd_out(~fnd_font[e_font1]);
            #else 
              if(fnd_fg -> dp_x1000_flag == 1) fnd_out((~fnd_font[d_buf /1000]) & 0x7f);
              else fnd_out((~fnd_font[d_buf /1000]) | 0x80);
            #endif            
            d_out(x1000, 1);            
      break;

    case 2:
            // x100 dis
            d_out(x1000, 0);
             #if en_font
              fnd_out(~fnd_font[e_font2]);
            #else 
              if(fnd_fg -> dp_x100_flag == 1) fnd_out((~fnd_font[d_buf %1000/100]) & 0x7f);
              else fnd_out((~fnd_font[d_buf %1000/100]) | 0x80);               
            #endif
            d_out(x100, 1);            
      break;  
    
    case 3:
            // x10 dis
            d_out(x100, 0);
             #if en_font
              fnd_out(~fnd_font[e_font3]);
            #else 
              if(fnd_fg -> dp_x10_flag == 1) fnd_out((~fnd_font[d_buf %100/10]) & 0x7f);
              else fnd_out((~fnd_font[d_buf %100/10]) | 0x80);              
            #endif
            d_out(x10, 1);            
      break;  

    case 4:
            // x1 dis
            d_out(x10, 0);
             #if en_font
              fnd_out(~fnd_font[e_font4]);
            #else 
              if(fnd_fg -> dp_x1_flag == 1) fnd_out((~fnd_font[d_buf %10]) & 0x7f);
              else fnd_out((~fnd_font[d_buf %10]) | 0x80);              
            #endif
            d_out(x1, 1);            
      break;   

           // led out
    case 5: 
           #if fnd_led 
             d_out(x1, 0);            
             Led_Byte_Out(led_buf); 
             d_out(led_en, 1);             
           #endif  
      break;    
  }
}
#elif FND_595_IF // 시리얼 IF

#endif

#endif
