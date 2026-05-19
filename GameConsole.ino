#include "Globals.h"
#include <Preferences.h>

Preferences prefs;
int highScores[4] = {0, 0, 0, 0};

// Define the actual objects here (extern declared in Globals.h)
TFT_eSPI tft = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&tft);
GameState state = MEMORY; // start in menu
int joyX;
int joyY;

void setup() {
  Serial.begin(9600);
  //PinModes
  pinMode(JOY_X_PIN, INPUT);
  pinMode(JOY_Y_PIN, INPUT);
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_B_PIN, INPUT_PULLUP);


  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_YELLOW);
  tft.setTextSize(3);
  tft.setCursor(10, 80);
  tft.println("Launching Games!");
  delay(750);

  sprite.setColorDepth(8);
  sprite.createSprite(WIDTH, HEIGHT);
  sprite.fillSprite(TFT_BLACK);
  sprite.pushSprite(0, 0);

  buzzerSetup();
  resetSnake();
  resetRunner();
  initMemoryColours();

  loadGameData();
}

void loop() {
  unsigned long frameStart = millis();

  // read input
  joyX = analogRead(JOY_X_PIN);
  joyY = analogRead(JOY_Y_PIN);

  //check exit button
  buttonB = digitalRead(BUTTON_B_PIN);
  if (buttonB == 0) {
    state = MENU;
  }

  // clear canvas
  // sprite.fillSprite(TFT_BLACK);

  updateBuzzer();

  // run current game
  switch (state) {
    case MENU: displayMenu(); break;
    case PONG:  playPong();  break;
    case SNAKE: playSnake(); break;
    case RUNNER: playRunner(); break;
    case MEMORY: playMemory(); break;
  }

  // push frame
  sprite.pushSprite(0, 0);

  // lock to ~60fps
  unsigned long frameTime = millis() - frameStart;
  if (frameTime < 16) delay(16 - frameTime);
}