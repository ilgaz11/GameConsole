#include "Globals.h"

//SNAKE VARIABLES
const int MAX_LENGTH = 80;
int snakeLength = 3;

int snakeX[MAX_LENGTH];
int snakeY[MAX_LENGTH];
int direction = 0;
int lastDirection = 0;

//GRID VARIABLES
int GRID_WIDTH = 270;
int GRID_HEIGHT = 216;
int CELL_SIZE = 27;
int CELL_AMT_X = GRID_WIDTH / CELL_SIZE;
int CELL_AMT_Y = GRID_HEIGHT / CELL_SIZE;

//FOOD VARIABLES
int foodX = random(0, CELL_AMT_X);
int foodY = random(0, CELL_AMT_Y);
int foodRadius = 11;

//COLOURS
uint16_t darkGreen = tft.color565(70, 150, 40);
uint16_t green = tft.color565(130, 220, 80);
uint16_t green2 = tft.color565(110, 190, 60);
uint16_t grey = tft.color565(120, 120, 120);
uint16_t snakeHead = tft.color565(180, 210, 255);
uint16_t snakeBody = tft.color565(60, 125, 215);

//GAME VARIABLES
unsigned long lastMoveTime = 0;
int moveInterval = 250;
int score = 0;


void readJoystick() {
  if (joyX < 800 && lastDirection != 3) {
    direction = 1;
  } else if (joyY < 800  && lastDirection != 4) {
    direction = 2; 
  } else if (joyX > 3200  && lastDirection != 1) {
    direction = 3;
  } else if (joyY > 3200  && lastDirection != 2) {
    direction = 4;
  } 
  
}

void resetSnake() {
  snakeLength = 3;
  direction = 2;
  lastDirection = 2;
  score = 0;

  for (int i = 0; i < MAX_LENGTH; i++) {
    snakeX[i] = 0;
    snakeY[i] = 0;
  }

  snakeX[0] = 4; snakeY[0] = 4; 
  snakeX[1] = 3; snakeY[1] = 4; 
  snakeX[2] = 2; snakeY[2] = 4;
}

void drawSnake() {
  for (int i = snakeLength - 1; i >= 0; i--) {
    uint16_t colour = (i == 0) ? snakeHead : snakeBody;
    int posX = snakeX[i] * CELL_SIZE + 12;
    int posY = snakeY[i] * CELL_SIZE + 12;
    sprite.fillRoundRect(posX, posY, 27, 27, 6, colour);
  }
}

void moveSnake() {
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  switch (direction) {
    case 1: snakeY[0]--; break;
    case 2: snakeX[0]++; break;
    case 3: snakeY[0]++; break;
    case 4: snakeX[0]--; break;
  }
  lastDirection = direction;

  if (snakeX[0] < 0 || snakeX[0] >= CELL_AMT_X ||
      snakeY[0] < 0 || snakeY[0] >= CELL_AMT_Y) {
        playTone(250, 200);
        resetSnake();
      }
  for (int i = 1; i < snakeLength; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      playTone(250, 200);
      resetSnake();
      return;
    }
  }
}

void drawGrid() {
  for (int c = 0; c < CELL_AMT_X; c++) {
    for (int r = 0; r < CELL_AMT_Y; r++) {
      uint16_t cell_colour = ((r + c) % 2 == 0) ? green : green2;
      sprite.fillRect(c*  CELL_SIZE + 12, r * CELL_SIZE + 12, CELL_SIZE, CELL_SIZE, cell_colour);
    }
  }
}

void spawnFood() {
  bool onSnake = true;
  while (onSnake) {
    foodX = random(0, CELL_AMT_X);
    foodY = random(0, CELL_AMT_Y);
    onSnake = false;
    for (int i = 1; i < snakeLength; i++) {
      if (foodX == snakeX[i] && foodY == snakeY[i]) {
        onSnake = true;
        break;
      }
    }
  }
}

void drawFood() {
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    spawnFood();

    snakeX[snakeLength] = snakeX[snakeLength - 1];
    snakeY[snakeLength] = snakeY[snakeLength - 1];
    snakeLength++;
    score++;
    playTone(750, 50);
  }
  int posX = foodX * CELL_SIZE + 25;
  int posY = foodY * CELL_SIZE + 25;
  sprite.fillCircle(posX, posY, foodRadius, TFT_RED);
}

void drawScore() {
  sprite.setTextColor(TFT_WHITE, darkGreen);
  sprite.setTextSize(2);
  sprite.setCursor(GRID_WIDTH + 17, 20);
  sprite.println(score);
}

void playSnake() {

  readJoystick();

  unsigned long now = millis();
  if (now - lastMoveTime > moveInterval ) {
    moveSnake();
    lastMoveTime = now;
  } 


  //draw
  // sprite.fillSprite(grey);
  sprite.fillSprite(darkGreen);
  // sprite.fillRect(12, 12, GRID_WIDTH, GRID_WIDTH, green);
  drawGrid();
  drawFood();
  drawSnake();
  drawScore();


}