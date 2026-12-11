#ifndef GAME_H
#define GAME_H

#include <LiquidCrystal_I2C.h>

#define DEBUG
#define RANGE 1024

constexpr int MAX_ATTEMPS = 10;
extern int target;

enum GameResult {
    UP,
    DOWN,
    CORRECT,
    OVER
};

void gameInit(LiquidCrystal_I2C lcd1, LiquidCrystal_I2C lcd2, int value);
bool gameUpdateInput(int value, unsigned long now);
GameResult gameSubmit(int guess);
int gameGetRemaining();

#endif