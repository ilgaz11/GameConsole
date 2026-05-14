#include "Globals.h"

//GAME VARIABLES
int blockSize = 50;

//COLOURS
uint16_t yellowM = tft.color565(250, 250, 0);
uint16_t redM = tft.color565(250, 10, 10); // light blue top
uint16_t greenM = tft.color565(10, 250, 10); // lighter bottom
uint16_t blueM = tft.color565(10, 10, 250); // lightest bottom
uint16_t bg = tft.color565(110, 110, 110);



void drawBoard() {
  sprite.fillSprite(bg);
  sprite.fillRect(WIDTH / 2 - blockSize / 2, 30, blockSize, blockSize, yellowM);
  sprite.fillRect(100, 80, blockSize, blockSize, redM);
  sprite.fillRect(WIDTH / 2 - blockSize / 2, 160, blockSize, blockSize, greenM);
  sprite.fillRect(200, 80, blockSize, blockSize, blueM);
}

void playMemory() {
  drawBoard();
}