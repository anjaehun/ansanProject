
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "lcd.h"

static LiquidCrystal_I2C lcd(0x27, 16, 2);  // 주소, 열, 행
static unsigned long startTime = 0;
static unsigned long lastUpdate = 0;
const unsigned long interval = 2000;

void Lcd_setup()
{
    lcd.init();
    lcd.backlight();
   

}
void Lcd_showDistance(float distance)
{
    lcd.setCursor(0, 0);
    lcd.print("Distance: ");
    lcd.setCursor(0, 1);
    lcd.print(distance, 1);
    _delay_ms(200);
    lcd.print("cm");

}

void time_setup()
{
    startTime = millis();
    lastUpdate = startTime;
    lcd.setCursor(11, 1);
    lcd.print("00:00");
    
}

void time_update()
{
    unsigned long now = millis();
    if (now - lastUpdate < interval) return;  
    lastUpdate = now;

    unsigned long sec = (now - startTime) / 1000;
    char buf[8];
    snprintf(buf, sizeof(buf), "%02lu:%02lu", (sec / 60) % 100, sec % 60);

    lcd.setCursor(11, 1);  
    lcd.print(buf);

}

