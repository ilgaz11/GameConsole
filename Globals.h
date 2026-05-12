#pragma once
#include <TFT_eSPI.h>
#include "Structs.h"

// Display
extern TFT_eSPI tft;
extern TFT_eSprite sprite;
#define WIDTH 320
#define HEIGHT 240

// Game states
enum GameState { MENU, PONG, SNAKE, RUNNER };
extern GameState state;

// Joystick
extern int joyX;
extern int joyY;
#define JOY_X_PIN 35
#define JOY_Y_PIN 34

//BUTTONS
#define BUTTON_A_PIN 32
extern int buttonA = 1;
#define BUTTON_B_PIN 33
extern int buttonB = 1;

//BUZZER
#define BUZZER_PIN 25
int buzzerFreq;

//MENU
extern int menuIndex;