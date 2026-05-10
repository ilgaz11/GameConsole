#include "Globals.h"

//SNAKE VARIABLES
int snakeLength = 3;
int snakeX = 121;
int snakeY = 121;
int direction;

int GRID_WIDTH = 220;
int CELL_SIZE = 22;
int cell_amount = GRID_WIDTH / CELL_SIZE;

uint16_t darkGreen = tft.color565(70, 150, 40);
uint16_t green = tft.color565(130, 220, 80);
uint16_t green2 = tft.color565(110, 190, 60);
uint16_t grey = tft.color565(120, 120, 120);

unsigned long lastMoveTime = 0;
int moveInterval = 200;

void readJoystick() {
  if (joyX < 800) {
    direction = 1;
  } else if (joyY < 800) {
    direction = 2; 
  } else if (joyX > 3200) {
    direction = 3;
  } else if (joyY > 3200) {
    direction = 4;
  } else {
    direction = 0;
  }
  
}

void moveSnake() {
  switch (direction) {
    case 1: snakeY -= CELL_SIZE; break;
    case 2: snakeX += CELL_SIZE; break;
    case 3: snakeY += CELL_SIZE; break;
    case 4: snakeX -= CELL_SIZE; break;
  }
  snakeX = constrain(snakeX, 11, 11 + CELL_SIZE * (cell_amount - 1));
  snakeY = constrain(snakeY, 11, 11 + CELL_SIZE * (cell_amount - 1));
}

void drawGrid() {
  for (int c = 0; c < cell_amount; c++) {
    for (int r = 0; r < cell_amount; r++) {
      uint16_t cell_colour = ((r + c) % 2 == 0) ? green : green2;
      sprite.fillRect(c*  22 + 10, r * 22 + 10, CELL_SIZE, CELL_SIZE, cell_colour);
    }
  }
}

void playSnake() {
  readJoystick();

  unsigned long now = millis();
  if (now - lastMoveTime > moveInterval ) {
    moveSnake();
    lastMoveTime = now;
  } 


  //draw
  sprite.fillSprite(grey);
  sprite.fillRect(0, 0, 240, 240, darkGreen);
  sprite.fillRect(10, 10, GRID_WIDTH, GRID_WIDTH, green);
  drawGrid();
  sprite.fillRect(snakeX, snakeY, 20, 20, TFT_BLUE);


}