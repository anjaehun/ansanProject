

/*
  2023, 11, 22
  송명규
  010-2402-4398
  mgsong@hanmail.net 

  V1.0 == 2023, 11, 22 = 최초작성
  */


#ifndef __My_Arduino_ADC_LIB__
#define __My_Arduino_ADC_LIB__


int adc_AVG_read(char ch, char loop)
{
  unsigned int buf = 0;
  char k;

  for(k = 1; k <= loop; k++)
   {
     buf += analogRead(ch); 
   } 
   
 return (buf/loop); 
}

#endif
