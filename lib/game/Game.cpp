#include <Arduino.h>
#include <Game.h>
#define DEBUG

int target;
static int reminingAttempts = MAX_ATTEMPS;
static bool inputPending = false;
int preValue = 0;
unsigned long preMillis = -1000;

void gameInit(LiquidCrystal_I2C lcd1, LiquidCrystal_I2C lcd2, int value){
    
    reminingAttempts = MAX_ATTEMPS;
    target = random(0, RANGE);
    
    preValue = value;
    preMillis = millis();
    inputPending = false;

    lcd1.clear(); 
    lcd2.clear();
    
    lcd1.setCursor(0, 0); lcd1.print("GAME");
    lcd2.setCursor(0, 0); lcd2.print("START");
};

bool gameUpdateInput(int value, unsigned long now) {
    
    if (abs(value - preValue) > 3) {
        preValue = value;
        preMillis = now;
        inputPending = true;
    }

    if (!inputPending || now - preMillis < 1000UL) {
        return false;
    }

    inputPending = false;
    preMillis = now;
    return true;
};

GameResult gameSubmit(int guess) {
    
    reminingAttempts--;

    GameResult result = OVER;
    
    if ( target == guess ) {
        result = CORRECT;
    } else if ( reminingAttempts == 0 ) {
        result = OVER;
    } else if ( target < guess ) {
        result = DOWN;
    } else if ( target > guess ) {
        result = UP;
    }

    return result;
}

int gameGetRemaining() {
    return reminingAttempts;
}