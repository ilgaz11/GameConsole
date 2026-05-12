#include "Globals.h"

//GAME VARIABLES
const int GROUND_Y = 210;

uint16_t grey = tft.color565(70, 70, 70);
uint16_t blue = tft.color565(110, 110, 200);


//OBSTACLES VARIABLES
const int MAX_OBSTACLES = 8;
Obstacle obstacles[MAX_OBSTACLES];

Player player;

bool overlaps(Rect a, Rect b) {
  return a.x < b.x + b.w &&
        a.x + a.w > b.x &&
        a.y < b.y + b.h &&
        a.y + a.h > b.y;
}

void drawObstacle(Obstacle ob) {
  if (ob.active) {
    sprite.fillRect(ob.bounds.x, ob.bounds.y, ob.bounds.w, ob.bounds.h, ob.colour);
  }
}

void resetRunner() {
  player.body = {50, GROUND_Y - 25, 25, 25};
  player.velY = 0;
  player.onGround = true;
  player.colour = blue;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacles[i].active = false;
  }
}

void drawPlayer() {
  sprite.fillRect(player.body.x, player.body.y, player.body.w, player.body.h, player.colour);
}




void playRunner() {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    drawObstacle(obstacles[i]);
  }


  //draw
  sprite.fillSprite(TFT_WHITE);
  sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT, grey);
  drawPlayer();
}