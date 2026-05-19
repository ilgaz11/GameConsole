#include "Globals.h"

//SNAKE VARIABLES
const int MAX_LENGTH = 80;
int snakeLength = 3;

int snakeX[MAX_LENGTH];
int snakeY[MAX_LENGTH];
int direction = 0;
int lastDirection = 0;

//GRID VARIABLES
const int GRID_WIDTH = 270;
const int GRID_HEIGHT = 216;
const int CELL_SIZE = 27;
const int CELL_AMT_X = GRID_WIDTH / CELL_SIZE;
const int CELL_AMT_Y = GRID_HEIGHT / CELL_SIZE;

//FOOD VARIABLES
int foodX = random(0, CELL_AMT_X);
int foodY = random(0, CELL_AMT_Y);
int foodRadius = 11;

//COLOURS
uint16_t darkGreen = tft.color565(70, 150, 40);
uint16_t green = tft.color565(130, 220, 80);
uint16_t green2 = tft.color565(110, 190, 60);
uint16_t snakeHead = tft.color565(180, 210, 255);
uint16_t snakeBody = tft.color565(60, 125, 215);

//GAME VARIABLES
unsigned long lastMoveTime = 0;
int moveInterval = 250;
int score = 0;


void readJoystick() {
  //check joystick value and adjust direction
  //prevent 180 degree turns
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
  //reset the game
  saveHighScore(1, score);
  snakeLength = 3;
  direction = 2;
  lastDirection = 2;
  score = 0;

  //reset all segments of snake
  for (int i = 0; i < MAX_LENGTH; i++) {
    snakeX[i] = 0;
    snakeY[i] = 0;
  }

  //place snake in the middle of grid
  snakeX[0] = 4; snakeY[0] = 4; 
  snakeX[1] = 3; snakeY[1] = 4; 
  snakeX[2] = 2; snakeY[2] = 4;
}


void drawSnake() {
  //draw each segment
  for (int i = snakeLength - 1; i >= 0; i--) {
    uint16_t colour = (i == 0) ? snakeHead : snakeBody;
    int posX = snakeX[i] * CELL_SIZE + 12;
    int posY = snakeY[i] * CELL_SIZE + 12;
    sprite.fillRoundRect(posX, posY, 27, 27, 6, colour);
  }
}

void moveSnake() {
  //move each segment up the line 
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  //change direction given by joystick
  switch (direction) {
    case 1: snakeY[0]--; break;
    case 2: snakeX[0]++; break;
    case 3: snakeY[0]++; break;
    case 4: snakeX[0]--; break;
  }
  lastDirection = direction;

  //check if snake hits a wall
  if (snakeX[0] < 0 || snakeX[0] >= CELL_AMT_X ||
      snakeY[0] < 0 || snakeY[0] >= CELL_AMT_Y) {
        playTone(250, 200);
        resetSnake();
  }

  //check if snake hits itself
  for (int i = 1; i < snakeLength; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      playTone(250, 200);
      resetSnake();
      return;
    }
  }
}

void drawGrid() {
  //draw alternating coloured grid
  for (int c = 0; c < CELL_AMT_X; c++) {
    for (int r = 0; r < CELL_AMT_Y; r++) {
      uint16_t cell_colour = ((r + c) % 2 == 0) ? green : green2;
      sprite.fillRect(c * CELL_SIZE + 12, r * CELL_SIZE + 12, CELL_SIZE, CELL_SIZE, cell_colour);
    }
  }
}

void spawnFood() {
  bool onSnake = true;
  //keep randomizing position until food not in same cell as snake
  while (onSnake) {
    //place food in random cell
    foodX = random(0, CELL_AMT_X);
    foodY = random(0, CELL_AMT_Y);
    onSnake = false;
    //check if snake is already in that cell
    for (int i = 1; i < snakeLength; i++) {
      if (foodX == snakeX[i] && foodY == snakeY[i]) {
        onSnake = true;
        break;
      }
    }
  }
}

void drawFood() {
  //check if snake eats fod
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    spawnFood();
    //increase snake length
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
  //draw score in top right
  sprite.setTextColor(TFT_WHITE, darkGreen);
  sprite.setTextSize(2);
  sprite.setCursor(GRID_WIDTH + 17, 20);
  sprite.println(score);

  sprite.setTextSize(1);
  sprite.setCursor(GRID_WIDTH + 17, 40);
  sprite.print("HI:");
  sprite.print(highScores[1]);
}

void playSnake() {
  //get input
  readJoystick();

  //move snake every time interval
  unsigned long now = millis();
  if (now - lastMoveTime > moveInterval ) {
    moveSnake();
    lastMoveTime = now;
  } 


  //clear canvas
  sprite.fillSprite(darkGreen);
  // sprite.fillRect(12, 12, GRID_WIDTH, GRID_WIDTH, green);
  drawGrid();
  drawFood();
  drawSnake();
  drawScore();


}