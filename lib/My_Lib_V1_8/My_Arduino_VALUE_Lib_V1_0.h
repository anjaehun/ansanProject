
/*SS
2026, 03, 17 
송명규 
010 - 2402 - 4398
 mgsong @hanmail.net
            
V1.0 ==  2026, 03, 17 = 최초작성

*/


#ifndef  __value__
#define  __value__

struct _CNT_
{
  uint16_t cnt16;
  uint8_t  cnt8;
  uint16_t t_loop;
  uint8_t  sec;
  uint8_t  min;
  uint8_t  hour;

  uint8_t t300_loop;
  uint8_t t500_loop;
  uint8_t t700_loop;
  uint8_t t1000_loop;
}cnt = {1234, 0, 0, 0, 35, 0, 0,0,0,0};
struct _CNT_ *ct = &cnt;

_CNT_  cnt1 = {5678, 0, 0, 0, 15};
_CNT_ *ct1 = &cnt1;
_CNT_ cnt2 = {5678, 0, 0, 0, 15};
_CNT_ *ct2 = &cnt2;


typedef struct
{
  uint8_t t1_flag : 1;
  uint8_t t2_flag :1;
  uint8_t run_flag:2;
  uint8_t tm_flag:1;
  uint16_t ok_flag : 4;
  uint16_t smg_flag: 2;

  uint8_t t300_flag: 2;
  uint8_t t500_flag: 1;
  uint8_t t700_flag: 3;
  uint8_t t1000_flag: 2;
  uint8_t sec_flag : 2;
  uint8_t key_flag : 1;
  char rx_end_flag : 1;
}__FLAG__;

__FLAG__  flag = {
                   .t1_flag = 0,
                   .t2_flag = 0,
                   .run_flag = 0,
                   .tm_flag = 0,
                   .ok_flag = 8,
                   .smg_flag = 0,

                   .t300_flag = 3,
                   .t500_flag = 0,
                   .t700_flag = 6,
                   .t1000_flag = 2,
                   .sec_flag = 1,
                   .key_flag = 0,
                   .rx_end_flag = 0
                 };
__FLAG__  *fg = &flag;

__FLAG__ flag1 = {0,0,0,1};
__FLAG__ *fg1 = &flag1;

char d_buf[50];

uint8_t led_buf = 0;
uint8_t key = 0x00;

#endif

