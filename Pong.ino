#include "Globals.h"

//BALL VARIABLES
int ballX = 160;
int ballY = 120;
int ballVelX = 8;
int ballVelY = 4;
int ballRadius = 10;

//PLAYER VARIABLES
int playerX = 10;
int playerY = HEIGHT / 2;
const int playerLength = 48;
const int playerWidth = 12;

//OPPONENT VARIABLES
int oppX = WIDTH - 22;
int oppY = HEIGHT / 2;
int oppVel = 5;

//GAME VARIABLES
int playerScore = 0;
int oppScore = 0;
unsigned long timeLastPoint = 0;
unsigned long updateInterval = 5000;
int playerStreak = 0;

void resetPong() {
  ballVelX *= -1;
  ballX = (ballVelX < 0) ? 282 : 48;
  ballY = random(10, 200);
  ballVelY = 4;
  if (ballVelX > 0) ballVelX = 8;
  else ballVelX = -8;
  timeLastPoint = millis();
  // oppY = HEIGHT / 2;
  // playerY = HEIGHT / 2;
}

void drawPoints() {
  sprite.setTextColor(TFT_WHITE, TFT_BLACK);
  sprite.setTextSize(3);
  sprite.setCursor((WIDTH/2) - 38, 7);
  sprite.println(playerScore);
  sprite.setCursor((WIDTH/2) + 20, 7);
  sprite.println(oppScore);
  //display highscore
  sprite.setTextColor(TFT_GREEN, TFT_BLACK);
  sprite.setTextSize(1);
  sprite.setCursor((WIDTH/2) - 18, 35);
  sprite.print("HI: ");
  sprite.println(highScores[0]);
  // sprite.setCursor((WIDTH/2) + 20, 25);
  // sprite.println(timeLastPoint);
}

void playPong() {
  //increase ball speed with time
  unsigned long now = millis();
  if (now - timeLastPoint > updateInterval) {
    if (ballVelX > 0) ballVelX++;
    else ballVelX--;
    ballVelX = constrain(ballVelX, -15, 15);
    timeLastPoint = now;
  }

  // update ball position
  ballX += ballVelX;
  ballY += ballVelY;

  // move player by joystick
  int joyOffset = (joyX - 2048) / 400;
  playerY += joyOffset;
  playerY = constrain(playerY, 5, HEIGHT - 5 - playerLength);
  // if (playerY < 5) playerY = 5;
  // if (playerY + playerLength > HEIGHT - 5) playerY = HEIGHT - 5 - playerLength;

  // bounce ball off top/bottom
  if (ballY - ballRadius <= 0 || ballY + ballRadius >= HEIGHT) {
    ballVelY *= -1;
    playTone(400, 20);
  } 

  // check if ball goes off screen left/right
  if (ballX + 18 <= 0) {
    resetPong();
    oppScore++;
    //check high streak
    saveHighScore(0, playerStreak);
    playerStreak = 0;
    playTone(150, 100);
  } else if (ballX - 18 >= WIDTH) {
    resetPong();
    playerScore++;
    playerStreak++;
    playTone(700, 100);
  }


  // bounce off player
  if (ballX < 31 && ballX > 13) {
    if ((ballY > playerY && ballY < playerY + playerLength) && ballVelX < 0) {
      ballVelX *= -1;
      if (joyOffset > 0) 
        ballVelY--;
      else if (joyOffset < 0) {
        ballVelY++;
      }
      playTone(450, 30);
    }
  }

  // bounce off opponent
  if (ballX < WIDTH - 13 && ballX > WIDTH - 31) {
    if ((ballY > oppY && ballY < oppY + playerLength) && ballVelX > 0) {
      ballVelX *= -1;
      ballVelY += random(-1, 2);
      playTone(350, 30);
    }
  }
  ballVelY = constrain(ballVelY, -8, 8);

  // move opponent
  if (ballY > oppY + playerLength / 2) oppY += oppVel;
  else if (ballY < oppY + 10) oppY -= oppVel;
  oppY = constrain(oppY, 5, HEIGHT - playerLength - 5);


  // clear canvas
  sprite.fillSprite(TFT_BLACK);
  drawPoints();
  //draw players and ball
  sprite.fillCircle(ballX, ballY, ballRadius, TFT_WHITE);
  sprite.fillRect(playerX, playerY, playerWidth, playerLength, TFT_CYAN);
  sprite.fillRect(oppX, oppY, playerWidth, playerLength, TFT_RED);
  //draw center lines
  for (int y = 0; y < HEIGHT; y += 35) {
      sprite.drawLine(WIDTH / 2, y, WIDTH / 2, y + 20, TFT_WHITE);
  }
}