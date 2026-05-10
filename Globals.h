#pragma once
#include <TFT_eSPI.h>

// Display
extern TFT_eSPI tft;
extern TFT_eSprite sprite;
#define WIDTH 320
#define HEIGHT 240

// Game states
enum GameState { MENU, PONG, SNAKE, TETRIS };
extern GameState state;

// Joystick
extern int joyX;
extern int joyY;
#define JOY_X_PIN 35
#define JOY_Y_PIN 34