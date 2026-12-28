

/*
  1998, 07, 12
  송명규
  010-2402-4398
  mgsong@hanmail.net 

  V1.0 == 1998, 07, 12 = 최초작성 
  V1.2 == 2015, 04, 30 = Tx 함수 추가
  V1.4 == 2023, 11, 28 = Interrupt 함수 추가 
  V1.6 == 2024, 06, 10 = uart init 추가 및 수정
*/

#ifndef __My_Mcu_UART_LIB__
#define __My_Mcu_UART_LIB__

 char buf_;

// 2024, 06, 10 == 수장 및 추가
void uart_init(int bps) 
{
  UCSR0A = 0x00;  // flag  clr, 
  UCSR0B = 0x98; //rx,tx en, rx int on
  UCSR0C = 0x06; //n-p,1-stop, 8Bit data
  UBRR0H = 0x00;

// 동작 주파수에 다른 전송속도 설정 == 즉 통신속도 설정
#if m8hz // Arduino에 해당 됨 
    if(bps == 9600) UBRR0L = 51;
    else if(bps == 19200)  UBRR0L = 25;
    else if(bps == 57200)  UBRR0L = 8;
    else if(bps == 115200) UBRR0L = 3; 
#elif m16hz
    if(bps == 9600) UBRR0L = 51;
    else if(bps == 19200)  UBRR0L = 25;
    else if(bps == 57200)  UBRR0L = 8;
    else if(bps == 115200) UBRR0L = 3; 
#elif m11_0592hz
    if(bps == 9600) UBRR0L = 51;
    else if(bps == 19200)  UBRR0L = 25;
    else if(bps == 57200)  UBRR0L = 8;
    else if(bps == 115200) UBRR0L = 3; 
#elif m7_3738hz
    if(bps == 9600) UBRR0L = 51;
    else if(bps == 19200)  UBRR0L = 25;
    else if(bps == 57200)  UBRR0L = 8;
    else if(bps == 115200) UBRR0L = 3; 
#endif
 
  // 115200bps = 16mhz
 // UBRR0L =  8;  //103; //8mhz, 9600, 103 - 16mhz, 47 = 7.2738mhz, 

  // 전체 인터럽 ON
  SREG |= 0x80;
}  

// tx redy chk
char tx_chk(void)
{                
   // uart 0
    if(bit_chk(UCSR0A, 5)) return 1; // UCSR0A, UDRE0 bit chk ==>> �۽��غ�� OK
    else return 0; // NO REDY
}

// 1 byte char tx
void tx_send(unsigned char tx_data)
{
  while(tx_chk() == 0);
  // while(!(UCSRA & 0x20));
  
  if(tx_chk() == 1)  
   {
     UDR0 = tx_data;  // uart 0     
   } 
}

// String Tx
void tx_str(unsigned char *tx_d) 
{   
  //unsigned char buf;         
  // uart 
  while(*tx_d != '\0')
  {
    tx_send(*tx_d);
    tx_d++;
  }
} 

void tx(unsigned char *tx_d, char lans) 
{   
 do
  {
    tx_send(*tx_d);
    tx_d++;
    lans--; 
  }while( lans != 0);
}

// Interrupt 수신 함수 추가

// 2023, 10월까지는 이상없이 잘 동작하다가 최근 2023년 11월 말 부터는 
// 인터럽트 수신 함수가 동작하지 않고 빌더 에러를 발생 시킴니다
// 에러 내용은 Rx_UART_Vect 가 멀티로 선언 되었다는 내용입니다.
// 이는 Arduino가 업그레이드 되면서 Arduino 자체에서 먼저 선언되어 있어
// 유저가 사용을 못 합니다. 만약 사용시에는 멀티로 선온되어 있다는 빌드, 에러 메세지를
// 출력합니다. == 이 부분은 좀 더 제가 연구하여 사용할수 있게 라이브러리 수정하여 올려
// 드리겠습니다.
// 그외 MCU 방식의 UART 초기화 및 송신기능은 아주 잘 동작합니다.

/*
//void serialEvent()
// MCU 방식 Rx IRQ func
My_ISR(USART_RX_vect)
{
  buf_ = UDR0;
   //buf = getchar();
 // buf = Serial.read();
 // tx_str(buf);
 dev_printf("Rx =  %c", buf_);
 rx_end_flag = 1;
}
*/
#endif


