

/*
My Arduino WiFi ESP8266 Lib == V1.0   

프로그램머: 송명규
Hp: 010 - 2402 4398
e-mail : mgsong@hanmail.net
V1.0 == 2024, 12, 15 == 최조 작성 == AIOT 1기생

*/


#ifndef __MY_Arduino_ESP8266_LIB__
#define __MY_Arduino_ESP8266_LIB__

void esp8266_comchk(char rx_data)
{
  switch(rx_data)
   {
    case '0': my_port.println("AT"); break; //AT 모드 확인 준비상태 확인 = OK
    case '1': my_port.println("AT+RST"); break; // ESP8266 RESET = OK
    case '2': my_port.println("AT+GMR"); break; // 모듈버전 확인
    case '3': my_port.println("AT+CWMODE?"); break; // 현재모드 확인 : 1=Client, 2=server, 3= 디바이스 + AP 설정
    case '4': my_port.println("AT+CWMODE=1"); break; // Client Mode Set
    case '5': my_port.println("AT+CWLAP"); break; // Client Mode에서 AP List 출력
    case '6': my_port.println("AT+CWJAP?"); break;  // 현재 연결된 AP List 출력
    case '7': // AP에 연결하기
             my_port.println("AT+CWJAP=\"KT_GiGA_00BA\",\"ezd50cd822\"");
          break; 
    case '8': my_port.println("AT+CIFSR"); break; //AP에 접속된 Client IP주소 출력
    case '9': // 서버에 연결하기, OK
              my_port.println("AT+CIPSTART=\"TCP\",\"172.30.1.24\",5000");
          break;    
    case 'a': my_port.println("AT+CIPSEND=7"); // Server로 전송할 byte 수
              delay(150);
              my_port.println("\nmgsong");
              break;  
    case 'b': my_port.println("AT+CIPCLOSE"); break; // TCP Server 연결 종료
    case 'c': my_port.println("AT+CWQAP"); break;    //  AP연결종료 = AP 접속해제   
   }
}


void exp8266_init(void)
{
//at command tx
Serial.print("AT\r\n");
my_port.println("AT");
delay(1000);

//esp8266 ret
Serial.print("AT+RST\r\n");
my_port.println("AT+RST");
delay(1000);

//esp8266 mode chk == 1:Client, 2: Server
Serial.print("AT+CWMODE?\r\n");
my_port.println("AT+CWMODE?"); 
delay(1000);

//esp8266 mode chk == 1:Client, 2: Server, 3: esp to esp
Serial.print("AT+CWMODE?\r\n");
my_port.println("AT+CWMODE=1");
delay(1000);

//esp8266 AP All List Output == Client Mode에서 AP List 출력
Serial.print("AT+CWLAP\r\n");
my_port.println("AT+CWLAP");
delay(1000);

// 현재 연결된 AP List 출력
Serial.print("AT+CWJAP?\r\n");
my_port.println("AT+CWJAP?");  // 현재 연결된 AP List 출력
delay(1000);

// esp8266 AP == AP에 연결하기
Serial.print("AT연결하기\r\n");
my_port.println("AT+CWJAP=\"KT_GiGA_00BA\",\"ezd50cd822\"");
delay(3000);

//Client ip adderss //AP에 접속된 Client IP주소 출력 == Client Mode에서만 동작함
Serial.print("AT+CIFSR\r\n");
my_port.println("AT+CLFSR");
delay(1000);

// Server 연결
Serial.print("Server 연결하기\r\n");
my_port.println("AT+CIPSTART=\"TCP\",\"172.30.1.24\",5000");
delay(1000);

//Data TX
Serial.print("전송 byte수 = 18\r\n"); // 전송할 Byte 수
my_port.println("AT+CIPSEND=18"); // 전송할 Byte 수
delay(1000);
Serial.print("ESP8266 init OK!!!\r\n");
my_port.println("ESP8266 init OK!!!");
}

#endif

