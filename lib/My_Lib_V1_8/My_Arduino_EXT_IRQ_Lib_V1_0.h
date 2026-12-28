

/*
  2023, 11, 22
  송명규
  010-2402-4398
  mgsong@hanmail.net 

  V1.0 == 2023, 11, 21 = 최초작성
  */

#ifndef __My_Arduino_IRQ_LIB__
#define __My_Arduino_IRQ_LIB__

#if Arduino 
  void EXT_IRQ();
#endif

extern volatile int cnt = 1234;

enum MODE_
{
  LOW_     = 0x00,
  CHANGE_  = 0x01,
  FALLING_ = 0x02,  
  RISING_  = 0x03
}mode;


struct IRQ_VALUE_
{
  char irq_mode;
  char irq_flag;
}irq_value;
struct IRQ_VALUE_ *IRQ_Vlu = &irq_value;

enum IRQ_PIN_
{
  Irq_0 = 2, // int0 = D2
  Irq_1 = 3  // int1 = D3
}Irq_pin;
 
#if Mcu
   #define EXT_0_EN   EIMSK = 0x01;
   #define EXT_1_EN   EIMSK = 0x02;
   #define EXT_IRQ_DS EIMSK = 0x00;   
#endif

#define IRQ_EN  SREG |= 0x80 // 전체 인터럽트를 ON
#define IRQ_DS  SREG &= 0x7f // 전체 인터럽트를 OFF

void mode_set()
{
  #if Arduino
    switch(IRQ_Vlu -> irq_mode)
     {
       case LOW_:
         attachInterrupt(digitalPinToInterrupt(Irq_1),  EXT_IRQ, LOW);
         break;

       case CHANGE_:
         attachInterrupt(digitalPinToInterrupt(Irq_1),  EXT_IRQ, CHANGE);
         break;

       case FALLING_:   
         attachInterrupt(digitalPinToInterrupt(Irq_1),  EXT_IRQ, FALLING);
         break;

       case RISING_:
         attachInterrupt(digitalPinToInterrupt(Irq_1),  EXT_IRQ, RISING);
         break;
     }
  #elif Mcu
     EXT_1_EN;  // EIMSK = 0x01; // ext int 0 en
     EICRA = IRQ_Vlu -> irq_mode; // int0 상승 엣지로
     IRQ_EN;
  #endif
}

#if Arduino 
  void EXT_IRQ() 
#elif Mcu  
  ISR(INT0_vect)
#endif  
  { 
   IRQ_DS;// 전체 인터럽트를 OFF

 // RISING  
  #if RISING_Mode     
    if((digitalRead(Irq_1) == 1) && IRQ_Vlu -> irq_flag == 0)
    {
     _delay_ms(5);
    if((digitalRead(Irq_1) == 1) && IRQ_Vlu -> irq_flag == 0)
     {
      _delay_ms(3);
      if((digitalRead(Irq_1) == 1) && IRQ_Vlu -> irq_flag == 0)
       {
        // 프로젝트별로 기능 코딩
        _delay_ms(1);
                 
        cnt++; 
        (*IRQ_Vlu).irq_flag = 1;
       }
     }
    }
  #else
    if(IRQ_Vlu -> irq_flag == 0)
     {
      _delay_ms(5);
      if(IRQ_Vlu -> irq_flag == 0)
       {
        _delay_ms(3);
        if(IRQ_Vlu -> irq_flag == 0)
         {
          // 프로젝트별 기능 코딩
          _delay_ms(1);
          cnt++;

          (*IRQ_Vlu).irq_flag = 1;
         }
       }
     }
  #endif   

  IRQ_EN;
}

#endif


