#include "Globals.h"

//GAME VARIABLES
int blockSize = 70;
int displayX = 40;
int displayY = 40;
int offset = blockSize + 10;
int center = displayX + offset - 5;
unsigned long lastShowTime = 0;
int timeInterval = 1200;

enum MemState {SHOWING, GUESSING, CORRECT, WRONG};
MemState gameState = SHOWING;
int showIndex = 0;
int inputIndex = 0;
int currentGuess;


//COLOURS
uint16_t yellowA = tft.color565(250, 250, 0);
uint16_t redA = tft.color565(250, 10, 10); // light blue top
uint16_t greenA = tft.color565(10, 250, 10); // lighter bottom
uint16_t blueA = tft.color565(10, 10, 250); // lightest bottom
uint16_t yellowI = tft.color565(120, 120, 0);
uint16_t redI = tft.color565(120, 10, 10); // light blue top
uint16_t greenI = tft.color565(10, 120, 10); // lighter bottom
uint16_t blueI = tft.color565(10, 10, 120); // lightest bottom
uint16_t bg = tft.color565(110, 110, 110);
uint16_t border = tft.color565(60, 60, 60);

//CODE VARIABLES 
int code[50];
int codeLength = 0;
int col1 = yellowI;
int col2 = blueI;
int col3 = redI;
int col4 = greenI;


int readJoystickMem() {
  if (joyX < 100 && joyY < 100) {
    return 1;
  } else if (joyX < 100 && joyY > 3900) {
    return 0;
  } else if (joyX > 3900 && joyY < 100) {
    return 3;
  } else if (joyX > 3900 && joyY > 3900) {
    return 2;
  } else {
    return -1;
  }
}

void addColour() {
  if (codeLength >= 49) return;
  code[codeLength] = random(0, 4);
  codeLength++;
}

void flashColour(int colour) {
  col1 = yellowI;
  col2 = blueI;
  col3 = redI;
  col4 = greenI;

  switch (colour) {
    case 0: col1 = yellowA; break;
    case 1: col2 = blueA; break;
    case 2: col3 = redA; break;
    case 3: col4 = greenA; break;
    case -1: break;
    
  }
}

void showingState() {
  if (showIndex < codeLength) {
    flashColour(code[showIndex]);
    showIndex++;
  } else {
    flashColour(-1);
    gameState = GUESSING;
    inputIndex = 0;
  }
}

void resetMemoryGame() {
  codeLength = 0;
  //reset every slot
}

void drawBoard() {
  sprite.fillSprite(bg);
  sprite.fillRoundRect(displayX - 10, displayY - 10, offset * 2 + 10, offset * 2 + 10, 5, border);
  sprite.fillRoundRect(displayX, displayY, blockSize, blockSize, 4, col1);
  sprite.fillRoundRect(displayX + offset, displayY, blockSize, blockSize, 4, col2);
  sprite.fillRoundRect(displayX, displayY + offset, blockSize, blockSize, 4, col3);
  sprite.fillRoundRect(displayX + offset, displayY + offset, blockSize, blockSize, 4, col4);
  
  sprite.fillCircle(center, center, 18, border);
}

void drawScoreMem() {
  sprite.setTextColor(TFT_WHITE, bg);
  sprite.setTextSize(3);
  sprite.setCursor(WIDTH / 2 + 70, displayY);
  sprite.println(codeLength);
  sprite.setCursor(WIDTH / 2 + 75, displayY + 50);
  sprite.println(code[codeLength - 1]);
}

void playMemory() {
  unsigned long now = millis();

  switch (gameState) {
    case SHOWING:
      if (now - lastShowTime >= timeInterval) {
        lastShowTime = now;
        if (showIndex == 0 && codeLength == 0) {
          addColour();
        }
        showingState();
      }
      break;

      case GUESSING: {
      int guess = readJoystickMem();
      Serial.println(joyY);
      if (guess != -1) {
        if (guess == code[inputIndex]) {
          flashColour(guess); // light up the pressed colour as feedback
          inputIndex++;
          if (inputIndex == codeLength) {
            gameState = CORRECT;
            lastShowTime = now; // reuse timer for pause before next round
          }
        } else {
          gameState = WRONG;
          lastShowTime = now;
        }
      }
      break;
    }
        case CORRECT:
      if (now - lastShowTime >= timeInterval) {
        addColour();       // grow the sequence
        showIndex = 0;     // rewind playback
        gameState = SHOWING;
        lastShowTime = now;
      }
      break;

    case WRONG:
      flashColour(-1); // all dim, freeze on wrong state
      if (now - lastShowTime >= 2000) {
        resetMemoryGame();
        showIndex = 0;
        inputIndex = 0;
        gameState = SHOWING;
        lastShowTime = now;
      }
      break;
  }

  drawBoard();
  drawScoreMem();
  
}