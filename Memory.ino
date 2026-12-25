#include "Globals.h"

//GAME VARIABLES
int blockSize = 80;
int displayX = 30;
int displayY = 30;
int offset = blockSize + 10;
int center = displayX + offset - 5;
unsigned long lastShowTime = 0;
int timeInterval = 750;

enum MemState { SHOWING, GUESSING, CORRECT, WRONG };
MemState gameState = SHOWING;
int showIndex = 0;
int inputIndex = 0;
bool showingLit = false; // tracks lit or dim phase
int toneMem;

// Colours — initialised as 0, set properly in initMemoryColours()
uint16_t yellowA, redA, greenA, blueA;
uint16_t yellowI, redI, greenI, blueI;
uint16_t bg, border;

int code[50];
int codeLength = 0;
int col1, col2, col3, col4;

void initMemoryColours() {
  yellowA = tft.color565(250, 250, 0);
  redA    = tft.color565(250, 10, 10);
  greenA  = tft.color565(10, 250, 10);
  blueA   = tft.color565(10, 10, 250);
  yellowI = tft.color565(120, 120, 0);
  redI    = tft.color565(120, 10, 10);
  greenI  = tft.color565(10, 120, 10);
  blueI   = tft.color565(10, 10, 120);
  bg      = tft.color565(110, 110, 110);
  border  = tft.color565(60, 60, 60);
  // set defaults
  col1 = yellowI; col2 = blueI; col3 = redI; col4 = greenI;
}

int readJoystickMem() {
  if (joyX < 100 && joyY < 100)         return 1;
  else if (joyX < 100 && joyY > 3900)   return 0;
  else if (joyX > 3900 && joyY < 100)   return 3;
  else if (joyX > 3900 && joyY > 3900)  return 2;
  else                                   return -1;
}

void addColour() {
  if (codeLength >= 49) return;
  code[codeLength] = random(0, 4);
  codeLength++;
}

void flashColour(int colour) {
  col1 = yellowI; col2 = blueI; col3 = redI; col4 = greenI;
  switch (colour) {
    case 0: col1 = yellowA; toneMem = 400; break;
    case 1: col2 = blueA; toneMem = 500; break;
    case 2: col3 = redA; toneMem = 600; break;
    case 3: col4 = greenA; toneMem = 700; break;
    case -1: break;
  }
}

void showingState() {
  if (showingLit) {
    // dim phase — turn off, then advance
    flashColour(-1);
    playTone(toneMem, 50);
    showingLit = false;
    showIndex++;
    if (showIndex >= codeLength) {
      // finished sequence, hand off to player
      gameState = GUESSING;
      showIndex = 0;
      inputIndex = 0;
    }
  } else {
    // lit phase — flash current colour
    flashColour(code[showIndex]);
    showingLit = true;
  }
}

void resetMemoryGame() {
  codeLength = 0;
  showIndex = 0;
  inputIndex = 0;
  showingLit = false;
  gameState = SHOWING;
}

void drawBoard() {
  sprite.fillSprite(bg);
  sprite.fillRoundRect(displayX - 10, displayY - 10, offset * 2 + 10, offset * 2 + 10, 7, border);
  sprite.fillRoundRect(displayX, displayY, blockSize, blockSize, 4, col1);
  sprite.fillRoundRect(displayX + offset, displayY, blockSize, blockSize, 4, col2);
  sprite.fillRoundRect(displayX, displayY + offset, blockSize, blockSize, 4, col3);
  sprite.fillRoundRect(displayX + offset, displayY + offset, blockSize, blockSize, 4, col4);
  sprite.fillCircle(center, center, 18, border);
}

void drawScoreMem() {
  if (codeLength == 0) return; // guard against empty sequence
  sprite.setTextColor(TFT_WHITE, bg);
  sprite.setTextSize(3);
  sprite.setCursor(WIDTH / 2 + 80, displayY);
  sprite.println(codeLength);
  sprite.setTextSize(2);
  sprite.setCursor(WIDTH / 2 + 65, displayY + 50);
  sprite.print("HI:");
  sprite.println(highScores[3]); // show persistent best
}

// debounce
unsigned long lastInputTime = 0;
const int inputCooldown = 400;
const int guessFlashTime = 500; // how long a guess stays lit
bool guessLit = false;

void playMemory() {
  unsigned long now = millis();

  // turn a guessed colour off once its time is up
  if (guessLit && now - lastInputTime >= guessFlashTime) {
    flashColour(-1);
    guessLit = false;
  }

  switch (gameState) {
    case SHOWING:
      if (now - lastShowTime >= timeInterval / 2) { // half interval per phase
        lastShowTime = now;
        if (showIndex == 0 && codeLength == 0) addColour();
        showingState();
      }
      break;

    case GUESSING: {
      if (now - lastInputTime >= inputCooldown) {
        int guess = readJoystickMem();
        if (guess != -1) {
          lastInputTime = now;
          flashColour(guess);
          guessLit = true;
          if (guess == code[inputIndex]) {
            inputIndex++;
            if (inputIndex == codeLength) {
              gameState = CORRECT;
              lastShowTime = now;
            }
          } else {
            gameState = WRONG;
            lastShowTime = now;
          }
        }
      }
      break;
    }

    case CORRECT:
      if (now - lastShowTime >= timeInterval) {
        addColour();
        showIndex = 0;
        showingLit = false;
        gameState = SHOWING;
        lastShowTime = now;
      }
      break;

    case WRONG:
      if (now - lastShowTime >= 2000) {
        saveHighScore(3, codeLength); // save before reset
        resetMemoryGame();
        lastShowTime = now;
      }
      break;
  }

  drawBoard();
  drawScoreMem();
}