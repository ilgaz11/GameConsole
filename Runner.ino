#include "Globals.h"

//GAME VARIABLES
const int GROUND_Y = 210;
const float GRAVITY = 1.8;
unsigned long lastSpawnTime = 0;
int spawnInterval = 4000;
float runnerScore = 0;
// int buttonALast = 1;




uint16_t grey = tft.color565(110, 110, 80);
uint16_t blue = tft.color565(110, 110, 200);


//OBSTACLES VARIABLES
const int MAX_OBSTACLES = 8;
Obstacle obstacles[MAX_OBSTACLES];
int obstacle_speed = 9;

//PLAYER VARIABLES
Player player;
int player_gnd = GROUND_Y - 25;
int jump_speed = 17;

bool overlaps(Rect a, Rect b) {
  return a.x < b.x + b.w &&
        a.x + a.w > b.x &&
        a.y < b.y + b.h &&
        a.y + a.h > b.y;
}

void spawnObstacle() {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacles[i].active) {
      if (random(0, 3) < 2) {
        //spawn obstacle
        obstacles[i].colour = grey;
        obstacles[i].type = 0;
        int height = random(30, 60);
        obstacles[i].bounds = {WIDTH, GROUND_Y - height, random(10, 70), height};
      } else {
        //spawn platform
        obstacles[i].colour = TFT_GREEN;
        obstacles[i].type = 1;
        obstacles[i].bounds = {WIDTH, random(130, 180), random(60, 160), random(9, 14)};
      }
      obstacles[i].active = true;

      return;
    }
  }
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
  runnerScore = 0;

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacles[i].active = false;
  }
}

void drawPlayer() {
  sprite.fillRect(player.body.x, player.body.y, player.body.w, player.body.h, player.colour);
}


void applyPhysics() {
// set false as default
  player.onGround = false;

  // check if player on ground
  if (player.body.y >= player_gnd) {
    player.body.y = player_gnd;
    player.velY = 0;
    player.onGround = true;
  }

  // apply gravity
  if (!player.onGround) {
    player.velY += GRAVITY;
  }

  // player.body.y += int(player.velY);
}


void handleJump() {
  buttonA = digitalRead(BUTTON_A_PIN);
  if (player.onGround && buttonA == LOW) {
    player.velY = -jump_speed;
    player.onGround = false;
    Serial.println("jumping!");
  }
  player.body.y += int(player.velY);
}


void moveObstacles() {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacles[i].active) {
      obstacles[i].bounds.x -= obstacle_speed;

      if (obstacles[i].bounds.x + obstacles[i].bounds.w < 0) {
        obstacles[i].active = false;
      }
    }
  }
}

void checkCollision() {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacles[i].active) {
      Obstacle ob = obstacles[i];
      if (overlaps(player.body, ob.bounds)) {
        //standing on platform
        if (ob.type == 1) {
          
          bool falling = player.velY > 0;
          bool isAbove = player.body.y + player.body.h - player.velY <= ob.bounds.y;
          if (falling && isAbove) {
          player.body.y = ob.bounds.y - player.body.h;
          player.onGround = true;
          player.velY = 0;
          } 
        } else {
          playTone(200, 50);
          resetRunner();
        }
        
      }
    }
  }
}

void drawRunnerScore() {
  sprite.setTextColor(TFT_BLACK, TFT_WHITE);
  sprite.setTextSize(3);
  sprite.setCursor(WIDTH - 70, 10);
  sprite.println(int(runnerScore));
}



void playRunner() {
  unsigned long now = millis();
  if (now - lastSpawnTime >= spawnInterval) {
    lastSpawnTime = now;
    spawnInterval = random(400, 1700);
    spawnObstacle();
  }



  applyPhysics();
  moveObstacles();
  checkCollision();
  handleJump();

  //update score
  runnerScore += 0.1;

  //draw background
  sprite.fillSprite(TFT_WHITE);
  sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT, grey);
  //draw obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    drawObstacle(obstacles[i]);
  }

  //draw player
  drawPlayer();
  drawRunnerScore();


  //debug info
  uint16_t debug= (player.onGround) ? TFT_GREEN : TFT_RED;
  sprite.fillRect(5, 5, 10, 10, debug);


  sprite.setTextSize(2);
  sprite.setCursor(25, 5);
  sprite.println(player.velY);
  sprite.setCursor(25, 20);
  sprite.println(player.body.x);
  sprite.setCursor(25, 35);
  sprite.println(player.body.y);
}