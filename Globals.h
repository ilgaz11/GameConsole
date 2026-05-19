#pragma once
#include <TFT_eSPI.h>
#include "Structs.h"
#include "Icons.h"
#include <Preferences.h>

extern Preferences prefs;
extern int highScores[4];


void buzzerSetup();
void resetSnake();
void resetRunner();
void resetPong();
void displayMenu();
void playPong();
void playSnake();
void playRunner();
void drawIcon(const uint16_t* , int , int , uint16_t );

// Display
extern TFT_eSPI tft;
extern TFT_eSprite sprite;
#define WIDTH 320
#define HEIGHT 240

// Game states
enum GameState { MENU, PONG, SNAKE, RUNNER, MEMORY };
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
int soundVal = 1;

//MENU
extern int menuIndex;