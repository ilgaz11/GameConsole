#include "Globals.h"

// Define the actual objects here (extern declared in Globals.h)
TFT_eSPI tft = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&tft);
GameState state = PONG; // start with pong for now
int joyX;
int joyY;

void setup() {
  Serial.begin(9600);
  pinMode(JOY_X_PIN, INPUT);
  pinMode(JOY_Y_PIN, INPUT);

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
}

void loop() {
  unsigned long frameStart = millis();

  // read input
  joyX = analogRead(JOY_X_PIN);
  joyY = analogRead(JOY_Y_PIN);

  // clear canvas
  sprite.fillSprite(TFT_BLACK);

  // run current game
  switch (state) {
    case PONG:  playPong();  break;
    case MENU:               break;
    case SNAKE:              break;
    case TETRIS:             break;
  }

  // push frame
  sprite.pushSprite(0, 0);

  // lock to ~60fps
  unsigned long frameTime = millis() - frameStart;
  if (frameTime < 16) delay(16 - frameTime);
}