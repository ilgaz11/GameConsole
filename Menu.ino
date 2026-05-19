#include "Globals.h"

int menuIndex = 0;
int sideIndex = 0;

const int gameCount = 4;
const char* gameNames[] = {"PONG", "SNAKE", "RUNNER", "MEMORY"};
bool joyMoved = false;
int oldButtonA = 1;

//MARGIN VARIABLES
int margin = 70;
bool inSideTab = false;
uint16_t iconColour1 = TFT_WHITE;
uint16_t iconColour2 = TFT_WHITE;
const uint16_t* soundIcon = iconSoundOn;
const uint16_t* statsIcon = iconStats;
bool inStats = false;



void checkJoystick() {
  if (joyY < 1500 && !inSideTab) {
    inSideTab = true;
    iconColour1 = TFT_BLACK;
    return;
  } else if (joyY > 2400 && inSideTab) {
    inSideTab = false;
    iconColour1 = TFT_WHITE;
    iconColour2 = TFT_WHITE;
  }
  //dont check joystick game index if in side tab
  if (inSideTab) {
    if (joyX < 1500 && !joyMoved) {
      if (sideIndex > 0) sideIndex--;
      joyMoved = true;
    } else if (joyX > 2400 && !joyMoved) {
      if (sideIndex < 1) sideIndex++;
      joyMoved = true;
    } else if (joyX > 1500 && joyX < 2400) {
    joyMoved = false;
    }
  } 
    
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

void loadGameData() {
  prefs.begin("console", false);
  soundVal = prefs.getInt("sound", 1);
  highScores[0] = prefs.getInt("pong", 2);
  highScores[1] = prefs.getInt("snake", 5);
  highScores[2] = prefs.getInt("runner", 32);
  highScores[3] = prefs.getInt("memory", 3);
  prefs.end();
}

void savePreferences() {
  prefs.begin("console", false);
  prefs.putInt("sound", soundVal);
  prefs.end();
}

void saveHighScore(int gameIndex, int score) {
  if (score > highScores[gameIndex]) {
    highScores[gameIndex] = score;
    prefs.begin("console", false);
    const char* keys[] = {"pong", "snake", "runner", "memory"};
    prefs.putInt(keys[gameIndex], score);
    prefs.end();
  }
}

void displayStats() {
  sprite.setTextSize(2);
  sprite.setCursor(90, 20);
  sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
  sprite.println("HIGH SCORES");
  sprite.drawLine(0, 45, WIDTH, 45, TFT_WHITE);

  sprite.setTextColor(TFT_WHITE, TFT_BLACK);
  for (int i = 0; i < gameCount; i++) {
      int yPos = 70 + (i * 40);
      sprite.setTextSize(2);
      sprite.setCursor(30, yPos);
      sprite.println(gameNames[i]);
      sprite.setCursor(210, yPos);
      sprite.println(highScores[i]);

    }


}


void checkButton() {
  buttonA = digitalRead(BUTTON_A_PIN);
  if (buttonA == 0) {
    playTone(650, 50);
    if (inSideTab) {
      if (sideIndex == 0) {
        if (buttonA == 0 && oldButtonA == 1) {
        soundVal *= -1;
        } 
      } else if (sideIndex == 1) {
        inStats = true;
      }
    } else {
      switch (menuIndex) {
        case 0: state = PONG; resetPong(); break;
        case 1: state = SNAKE; break;
        case 2: state = RUNNER; resetRunner(); break;
        case 3: state = MEMORY; break;
      }
    }

    }

  }


void displayMenu() {
  checkJoystick();
  checkButton();


    // clear canvas
  sprite.fillSprite(TFT_BLACK);

  if (buttonB == 0) {
    inStats = false;
  }

  if (inStats) {
    displayStats();
    return;
  }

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
    if (i == menuIndex && !inSideTab) {
      // highlighted item
      sprite.fillRect(20, yPos - 5, WIDTH - margin, 30, TFT_WHITE);
      sprite.setTextColor(TFT_BLACK, TFT_WHITE);
    } else {
      sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    }
    if (inSideTab) {
      sprite.fillRect(WIDTH - (margin / 2) - 3, 62 + sideIndex * 46, 36, 36, TFT_WHITE);
      soundIcon = (soundVal == 1) ? iconSoundOn : iconSoundOff;
      iconColour1 = (sideIndex == 0) ? TFT_BLACK : TFT_WHITE;
      iconColour2 = (sideIndex == 1) ? TFT_BLACK : TFT_WHITE;
    }
    sprite.setTextSize(2);
    sprite.setCursor(30, yPos);
    sprite.println(gameNames[i]);
  }

  // draw arrow indicator
  sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
  sprite.setCursor(10, 70 + (menuIndex * 40));
  sprite.println(">");

  drawIcon(soundIcon, WIDTH - (margin / 2), 65, iconColour1);
  drawIcon(statsIcon, WIDTH - (margin / 2), 109, iconColour2);
  

  oldButtonA = buttonA;
  Serial.println(soundVal);

}