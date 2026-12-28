#ifndef APP_H
#define APP_H

// uint8_t mode_cnt = 1; -> 기초 코드 
// 버튼 눌렀나 확인 하는 것 
char key_bit_avg(uint8_t sw)
{
  uint8_t buf = 0;

  if(d_in(sw) == 0)
  {//if-1
   delay(50);
   if(d_in(sw) == 0)
   { //if-2
    delay(30);
    if(d_in(sw) == 0)
    { //if-3
     delay(20);
     if(d_in(sw) == 0)
     { //if-4
      // key rd ok
      delay(10);
      buf = 1;

      while(d_in(sw) == 0){}
     } //if-4-end
    } //if-3-end
   } // if-2-end
  }//if-1-end

 return buf; 
}

void chk_func(char sw)
{
 do{
    asm("nop");
     asm("nop");
     asm("nop");
   }while(d_in(sw) == 0); 
}

char bit_key()
{
  uint8_t buf = 0;

  if(d_in(sw1) == 0) 
   {
     buf = key_bit_avg(sw1);
     if(buf != 0) buf = 1;
   }
  else if(d_in(sw2) == 0) 
   {
    buf = key_bit_avg(sw2);
    if(buf != 0) buf = 2;
   }
  else if(d_in(sw3) == 0) 
   {
    buf = key_bit_avg(sw3);
    if(buf != 0) buf = 3;
   } 

 // while(d_in(sw1) == 0 || d_in(sw2) == 0|| d_in(sw3) == 0){}

  fg -> key_flag = (buf != 0) ? 1 : 0;

  return buf;
}

char byte_key()
{
  uint8_t buf = 0;
   
   if((PIND & 0x04) != 0x04)  buf = (PIND & 0xc); // 0x18
  // else if((PIND & 0x08) != 0x08) buf = (PIND & 0x1c); //0x14
  // else if((PIND & 0x10) != 0x10) buf = (PIND & 0x1c); // 0x0c

  if((PIND & 0x1c) != 0x1c) buf = PIND & 0x1c;


  fg -> key_flag = (buf != 0) ? 1 : 0;
  return buf;
}

void key_chk()
{
  fg -> key_flag = 0;
  
  Serial.println(key);

  switch(key)
  {
    case 1:  
            // sw1 == up
            if(fg -> run_flag ==0) ct -> cnt16++;
        break;  

    case 2:  
            // sw2 = dn
            (mode_cnt > 7) ? mode_cnt = 1 : mode_cnt++;
        break;  

    case 3:  
            // sw3 = run/stop
            fg ->run_flag = !fg -> run_flag;
        break;          
  }

  key = 0;
}

// MsTimer2 인터럽트 = 200ms마다 자동 호출
// RUN 상태일 때만 카운트 +1
void tim2_irq()
{  
  Serial.println("mode_cnt"); 
  Serial.println(mode_cnt); 
  // start 모드 시 
  if(fg -> run_flag == 1)
  {
    switch (mode_cnt) {
      // 증가 모드
       
      case 1 :
          // 실행할 코드
          ct -> cnt16++;
          //  - 카운터 최대값은 2000으로 한다.

          //  - 카운터는 최기값은 1234로 한다.ct -> cnt16 -> 1234 
          if(ct -> cnt16 > 1999) ct -> cnt16 = 1234;  // 4자리 넘으면 0으로
          break;

      // 2:  프리셋 다운 카운터 기능  ==  설정된 카운터 값 부터 1식 감소   
      case 2:
          // 실행할 코드
          if(ct->cnt16 <= 0) ct -> cnt16 = 2000;  
          ct -> cnt16--;
        
          
          break;
      // 3:  프리셋 짝수 다운 카운터 == 설정된 카운터 값 부터 짝수로 다운    
      case 3:
          
          // 
          // 2 이하면 2000으로 (안하면 65534 됨)
          if(ct->cnt16 <= 2) ct -> cnt16 = 2000;
          // 홀수 일 경우 -> 초기에 -1
          else if( (ct->cnt16 % 2) == 1 ) ct -> cnt16 -= 1;
          // 짝수 일 경우 -> -2 때리기
          else ct -> cnt16 -= 2;


          break;
      // 4:  프리셋 홀수 업 카운터 == 설정된 카운터 값 부터 홀수로 업    
      case 4:
          // 짝수 일 경우 -> 초기에 +1
          if(ct->cnt16 % 2 == 0) ct->cnt16 +=1; // 짝수 일 때 초기값 홀수 로 설정
          // 홀수 일 경우 -> 초기에 +2
          else ct -> cnt16 += 2;
          // 2000 넘으면 1부터 다시
          if(ct->cnt16 > 2000) ct -> cnt16 = 1;
          break;
      // 5: 시계 기능 == 분 초만 구현 표시 = x1000, x100 ==>> 분표시, x10, x1 ==>> 초 표시    
      case 5:
          mode_cnt = 1; 
          // 실행할 코드
          break;      
      default:
          // 일치하는 case가 없을 때 실행
          break;

  }        
}
  // STOP 표시가 되어 있을 시 
  
    

  
}

// Timer1 인터럽트 = 1ms마다 자동 호출
// 1000ms 모이면 1초 증가
void tim1_irq()
{
  ct -> t_loop++;
  if(ct -> t_loop >= 1000)
  {
    ct -> t_loop = 0;
    ct -> sec++;
    if(ct -> sec >= 60) ct -> sec = 0;
  }
}

#endif
