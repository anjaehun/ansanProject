
/*
  V1.0 == 2026, 08, 27 = 삼국시대부터 내려온 기술을 정리하여 My Lib 함
                       = AioT 11기                


*/

#ifndef __SW_UART__
#define __SW_UART__


#include <SoftwareSerial.h>

#define My_Rx_Pin   3 //A2
#define My_Tx_Pin   2

#define WiFi_Rx_Pin   14  //A0
#define WiFi_Tx_Pin   15  //A1

#define Bt_Rx_Pin    16  // A2
#define Bt_Tx_Pin    17  // A3

#define rx_pin_init(pin)  pinMode(pin, INPUT)
#define tx_pin_init(pin)  pinMode(pin, OUTPUT)

SoftwareSerial My_Port(My_Rx_Pin, My_Tx_Pin);
SoftwareSerial WiFi_Port(WiFi_Rx_Pin, WiFi_Tx_Pin);
SoftwareSerial Bt_Port(Bt_Rx_Pin, Bt_Tx_Pin); 

#define My_Port_Init(bps) My_Port.begin(bps)
#define WiFi_Port_Init(bps) WiFi_Port.begin(bps)
#define Bt_Port_Init(bps) Bt_Port.begin(bps)

#endif