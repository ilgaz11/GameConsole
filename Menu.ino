#include "Globals.h"

int menuIndex = 0;
const int gameCount = 4;
const char* gameNames[] = {"PONG", "SNAKE", "RUNNER", "GAME4"};

bool joyMoved = false;

void checkJoystick() {
  //scroll up
  if (joyX < 1500 && !joyMoved) {
    if (menuIndex == 0) menuIndex = gameCount - 1;
    else menuIndex--;
    joyMoved = true;
    playTone(600, 20);
  } //scroll down
  else if (joyX > 2400 && !joyMoved) {
    if (menuIndex == gameCount - 1) {
      menuIndex = 0;
    } else {
      menuIndex++;
    }
    joyMoved = true;
    playTone(500, 20);
  } //reset joystick
  else if (joyX > 1500 && joyX < 2400) {
    joyMoved = false;
  }
}

void checkButton() {
  buttonA = digitalRead(BUTTON_A_PIN);
  if (buttonA == 0) {
    playTone(650, 50);
    switch (menuIndex) {
      case 0: state = PONG; resetPong(); break;
      case 1: state = SNAKE; break;
      case 2: state = RUNNER; break;
  }
  }


}

void displayMenu() {
  checkJoystick();
  checkButton();

    // clear canvas
  sprite.fillSprite(TFT_BLACK);
  // draw menu
  sprite.setTextSize(2);
  sprite.setCursor(90, 20);
  sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
  sprite.println("GAME CONSOLE");

  // draw divider
  sprite.drawLine(0, 45, WIDTH, 45, TFT_WHITE);

  // draw game list
  for (int i = 0; i < gameCount; i++) {
    int yPos = 70 + (i * 40);
    if (i == menuIndex) {
      // highlighted item
      sprite.fillRect(20, yPos - 5, WIDTH - 40, 30, TFT_WHITE);
      sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    } else {
      sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    }
    sprite.setTextSize(2);
    sprite.setCursor(30, yPos);
    sprite.println(gameNames[i]);
  }

  // draw arrow indicator
  sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
  sprite.setCursor(10, 70 + (menuIndex * 40));
  sprite.println(">");

}