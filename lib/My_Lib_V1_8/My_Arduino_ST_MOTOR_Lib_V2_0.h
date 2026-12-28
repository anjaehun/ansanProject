
// 송명규
// 010-2402-4398
// V1.0 = 아주 오래전에.... 1990년도에....
// V2.0 == 2026, 06, 23 AIOT 10기 

#ifndef __ST_Motor__
#define __ ST_Motor__

#define CW  1
#define CCW 2

#if L298_Driver
  // Pin
  #define A  8  //1
  #define B  9  //2
  #define A_ 10 //4 
  #define B_ 11 //8

  #define PH_1   1
  #define PH_2   2
  #define PH_1_2 3

  char mode = 1; // 1: 1상여자, 2: 2상여자, 3: 1-2상여자
  char *p;

  int delay_Time = 2;

  // 1상여자
  const char st_1ph_cw[] = {0x01, 0x02, 0x04, 0x08};
  const char st_1ph_ccw[] = {0x08, 0x04, 0x02, 0x01};

  // 2상여자
  const char st_2ph_cw[] ={0x03, 0x06, 0x0c, 0x09}; 
  const char st_2ph_ccw[] ={0x09, 0x0c, 0x06, 0x03}; 

  // 1-2상 여자 = 1상 + 2상 여자를 합친것
  //                           1상,  2상,  1상,   2상,  1상,  2상,  1상,   2상
  const char st_1_2ph_cw[] = {0x01, 0x03, 0x02, 0x06, 0x04, 0x0c, 0x08, 0x09}; 
  const char st_1_2ph_ccw[] ={0x09, 0x08, 0x0c, 0x04, 0x06, 0x02, 0x03, 0x01}; 

  void st_motor(char mode, char dir, int pulse_nb)
  {
   if(mode == PH_1_2)
    {
     // 1-2상 여자방식 = 0.9도 = 400pulse = pulse/8
     if(dir == CW) p = st_1_2ph_cw;
     else p = st_1_2ph_ccw;

     for(int k = 0; k <= pulse_nb; k++) // default 50
     {
      for(int i = 0; i <= 7; i++)
      {
        PORTB = p[i];
        delay(delay_Time);
      }
     }     
    }
   else
   {
     // 1상, 2상여자방식 = 1.8도 = 200 pulse
     if((mode == PH_1) && (dir == CW)) p = st_1ph_cw;
     else if((mode == PH_1) && (dir == CCW)) p = st_1ph_ccw;
     else if((mode == PH_2) && (dir == CW)) p = st_2ph_cw;
     else if((mode == PH_2) && (dir == CCW)) p = st_2ph_ccw;
   
     for(int k = 0; k <= pulse_nb; k++) // default 50 = pulse/4
     {
      for(int i = 0; i <= 3; i++)
      {
       PORTB = p[i];
       delay(delay_Time);
      }
     }      
   } 
}

// 2026 09, 04 AIOT11기 추가
void stm_stop()
{
 d_out(A, 0);
 d_out(B, OFF);
 d_out(A_, OFF);
 d_out(B_, OFF); 
}

void stm_init()
{
 pinMode(A, OUTPUT);
 pinMode(B, OUTPUT);
 pinMode(A_, OUTPUT);
 pinMode(B_, OUTPUT);
  
 d_out(A, 0);
 d_out(B, OFF);
 d_out(A_, OFF);
 d_out(B_, OFF); 
}

#elif A4988_Driver // Micro
  #define MS1 8
  #define MS2 9
  #define MS3 10

  #define Step 6
  #define Dir  5
  #define Ena  7  // 2026 09, 04 AIOT11기 추가

  enum{
        Full = 1,  // 1.8 = 200 pulse
        Half,      // 0.9 = 400 pulse
        Micro_4,   // 0.225 = 800 pulse
        Micro_8,   // 0.028125 = 1600 pulse
        Micro_16   // 0.0017578125 = 3200 pulse 
  }step;

  uint16_t delay_tim = 10;

  void stm_move(uint16_t pulse, char dir, uint16_t wait)
  {
    // dir out
    if(dir == CW) d_out(Dir, 1);  // cw
    else d_out(Dir, 0); // ccw

    // pulse out
    for(int i = 0; i <= pulse; i++)
    {
      d_out(Step , 1);
      delay(wait);
      d_out(Step , 0);
      delay(wait);
    }
  }

  void stm_stop()
  {
   d_out(Step, 0);
   d_out(Dir, 0);
  } 
  
  void Step_Mode_Set(char step_set)
  {
   switch(step_set)
   {
     case Full: // 1.8 = 200 pulse    
         d_out(MS1, 0);
         d_out(MS2, 0);
         d_out(MS3, 0);
       break;

     case Half:  // 0.9 = 400 pulse   
         d_out(MS1, 1);
         d_out(MS2, 0);
         d_out(MS3, 0);       
       break;

     case Micro_4: // 0.225 = 800 pulse  
         d_out(MS1, 0);
         d_out(MS2, 1);
         d_out(MS3, 0);       
       break;

     case Micro_8:  // 0.028125 = 1600 pulse   
         d_out(MS1, 1);
         d_out(MS2, 1);
         d_out(MS3, 0);       
       break;

     case Micro_16 : // 0.0017578125 = 3200 pulse 
         d_out(MS1, 1);
         d_out(MS2, 1);
         d_out(MS3, 1);       
       break;  
   }
  }

  void a4988_drv_init()
  {
    pinMode(MS1, OUTPUT);
    pinMode(MS2, OUTPUT);
    pinMode(MS3, OUTPUT);

    pinMode(Step, OUTPUT);
    pinMode(Dir, OUTPUT);
    pinMode(Ena, OUTPUT);// 2026 09, 04 AIOT11기 추가
   
    d_out(Ena, 0); // 2026 09, 04 AIOT11기 추가
    stm_stop();
  }
#endif

#endif