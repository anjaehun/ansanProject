

// V1.0 = 2026, 10, 15일 == 최초 작성 == AIOT 12기

#ifndef __FND_Font__
#define __FND_Font__

// fnd font data
// K-공통
const unsigned char fnd_font[] =
{
   // 0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   H,   L,   E,   o,   P,  F,
   0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x27,0x7f,0x6f,0x76,0x38,0x79,0x5c,0x73,0x71,
   // C,    d,    A,    u,    T,    r,    b,    n,  -  , blk,
   0x39, 0x5e, 0x77, 0x1c, 0x44, 0x50, 0x7c, 0x54, 0x40, 0x00};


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

#endif
