#include "Globals.h"

//GAME VARIABLES
const int GROUND_Y = 210;
const float GRAVITY = 4.6;
unsigned long lastSpawnTimeO = 0;
int spawnIntervalO = 2000;
int minSpawnO = 1000;
int maxSpawnO = 1600;

unsigned long lastSpawnTimeP = 0;
int spawnIntervalP = 12000;

float runnerScore = 0;

float cloudX1 = 30;
int cloudY1 = 25;
float cloudX2 = 220;
int cloudY2 = 55;

bool isDead = false;
unsigned long deadTime = 0;


//COLOURS
uint16_t grey = tft.color565(110, 110, 110);
uint16_t pColour = tft.color565(250, 210, 0);
uint16_t platColour = tft.color565(190, 100, 20);
uint16_t sky1 = tft.color565(135, 180, 235); // light blue top
uint16_t sky2 = tft.color565(165, 200, 240); // lighter bottom
uint16_t sky3 = tft.color565(195, 220, 250); // lightest bottom



//OBSTACLES VARIABLES
const int MAX_OBSTACLES = 8;
Obstacle obstacles[MAX_OBSTACLES];
float obstacleSpeed = 9.0;
int groundOffset = 0;

//PLAYER VARIABLES
Player player;
int player_gnd = GROUND_Y - 25;
int jump_speed = 21;
int jump_extra = 3;
bool jumping = false;

bool overlaps(Rect a, Rect b) {
  return a.x < b.x + b.w &&
        a.x + a.w > b.x &&
        a.y < b.y + b.h &&
        a.y + a.h > b.y;
}

void spawnObstacle(int choice) {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacles[i].active) {
      if (!choice) {
        //spawn obstacle
        obstacles[i].colour = grey;
        obstacles[i].type = 0;
        int height = random(20, 50);
        obstacles[i].bounds = {WIDTH, GROUND_Y - height, random(20, 55), height};
      } else {
        //spawn platform
        obstacles[i].colour = platColour;
        obstacles[i].type = 1;
        obstacles[i].bounds = {WIDTH, random(120, 175), random(40, 100), 12};
      }
      obstacles[i].active = true;

      return;
    }
  }
}



void drawObstacle(Obstacle ob) {
  if (!ob.active) return;
  if (ob.type == 0) {
    sprite.fillRect(ob.bounds.x, ob.bounds.y, ob.bounds.w, ob.bounds.h, tft.color565(170, 80, 50));
    sprite.fillRect(ob.bounds.x + 5, ob.bounds.y + 5, ob.bounds.w - 10, ob.bounds.h - 5, ob.colour);
    } else {
    sprite.fillRect(ob.bounds.x, ob.bounds.y, ob.bounds.w, ob.bounds.h, platColour);
    sprite.fillRect(ob.bounds.x, ob.bounds.y, ob.bounds.w, 3, tft.color565(180, 230, 110));
    }
}
  

void resetRunner() {
  //check highscore
  saveHighScore(2, runnerScore);
  //reset player
  player.body = {50, GROUND_Y - 25, 25, 25};
  player.velY = 0;
  player.onGround = true;
  player.colour = pColour;
  //reset score
  runnerScore = 0;

  //reset obstacle variables
  long int now = millis();
  lastSpawnTimeO = now;
  lastSpawnTimeP = now;
  obstacleSpeed = 9;
  spawnIntervalO = 2000;
  minSpawnO = 1000;
  maxSpawnO = 1600;
  spawnIntervalP = 12000;

  //reset obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacles[i].active = false;
  }
}

void drawPlayer() {
  int legOffset = (int(runnerScore * 3) % 2 == 0) ? 3 : -3;
  // body
  sprite.fillRoundRect(player.body.x + 3, player.body.y + 6, 20, 14, 2, player.colour);
  // head
  sprite.fillRoundRect(player.body.x + 16, player.body.y, 16, 14, 3, player.colour);
  //eye
  sprite.fillCircle(player.body.x + 26, player.body.y + 3, 3, TFT_BLACK);
  sprite.fillCircle(player.body.x + 27, player.body.y + 1, 2, TFT_WHITE);
  // legs — only animate when on ground
  if (player.onGround) {
    sprite.fillRect(player.body.x + 4, player.body.y + 20, 6, 5, player.colour);
    sprite.fillRect(player.body.x + 14 + legOffset, player.body.y + 20, 6, 5, player.colour);
  } else {
    // tucked legs when airborne
    sprite.fillRect(player.body.x + 4, player.body.y + 20, 6, 4, player.colour);
    sprite.fillRect(player.body.x + 14, player.body.y + 20, 6, 4, player.colour);
  }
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

}

void handleJump() {
  buttonA = digitalRead(BUTTON_A_PIN);
  if (player.onGround && buttonA == LOW) {
    player.velY = -jump_speed;
    player.onGround = false;
    jumping = true;
  } else if (buttonA == LOW && jumping && player.velY < 0) {
    player.velY -= jump_extra;
  } else {
    jumping = false;
  }

  player.velY = constrain(player.velY, -16, 15);
  player.body.y += int(player.velY);
}

void moveObstacles() {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacles[i].active) {
      obstacles[i].bounds.x -= int(obstacleSpeed);

      if (obstacles[i].bounds.x + obstacles[i].bounds.w < 0) {
        obstacles[i].active = false;
      }
    }
  }
  //increase speed
  if (obstacleSpeed < 16.) obstacleSpeed += 0.005;
  //increase spawn rate
  if (runnerScore > 100 ) {
    minSpawnO = 400; maxSpawnO = 800;
  } else if (runnerScore > 60) {
    minSpawnO = 600; maxSpawnO = 1000;
  } else if (runnerScore > 30) {
    minSpawnO = 700; maxSpawnO = 1200;
  }
  groundOffset = (groundOffset + int(obstacleSpeed)) % 20;
}

void checkCollision() {
  //check if player is colliding with environment
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (obstacles[i].active) {
      Obstacle ob = obstacles[i];
      if (overlaps(player.body, ob.bounds)) {
        //standing on platform
        if (ob.type == 1) {
          
          bool falling = player.velY > 0;
          bool isAbove = player.body.y + player.body.h - player.velY <= ob.bounds.y;
          if (falling && isAbove) {
          player.body.y = ob.bounds.y - player.body.h + 1;
          player.onGround = true;
          player.velY = 0;
          } 
        } else {
          isDead = true;
          deadTime = millis();
          player.colour = TFT_RED;
          playTone(200, 300);
        }
        
      }
    }
  }
}

void drawRunnerScore() {
  // speed bar
  // int barWidth = map(obstacleSpeed * 10, 90, 160, 0, 60);
  // sprite.fillRect(WIDTH - 70, 8, 60, 6, tft.color565(50, 50, 70));
  // sprite.fillRect(WIDTH - 70, 8, barWidth, 6, tft.color565(255, 180, 0));
  if (int(runnerScore) % 10 == 0 && runnerScore > 1) {
    playTone(700, 10);
  }

  // score
  sprite.setTextColor(TFT_WHITE, sky1);
  sprite.setTextSize(2);
  sprite.setCursor(WIDTH - 70, 18);
  sprite.print(int(runnerScore));

  // high score small
  sprite.setTextSize(1);
  sprite.setTextColor(TFT_BLACK, sky1);
  sprite.setCursor(WIDTH - 70, 35);
  sprite.print("HI:");
  sprite.print(highScores[2]);
}

void drawBackground() {
  sprite.fillRect(0, 0, WIDTH, GROUND_Y/3, sky1);
  sprite.fillRect(0, GROUND_Y/3, WIDTH, GROUND_Y/3, sky2);
  sprite.fillRect(0, GROUND_Y/3 * 2, WIDTH, GROUND_Y/3, sky3);
  sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT - GROUND_Y, grey);

  drawClouds();

  // for (int x = groundOffset; x < WIDTH; x += 60) {
  // sprite.fillRect(x, GROUND_Y + 10, 8, 4, tft.color565(90, 90, 65));
  // }
}

void drawClouds() {
  cloudX1 -= obstacleSpeed * 0.15;
  cloudX2 -= obstacleSpeed * 0.25;
  if (cloudX1 < -80) {
    cloudX1 = WIDTH;
    cloudY1 = 25 + random(-10, 10);
    }
  if (cloudX2 < -60) {
    cloudX2 = random(WIDTH, WIDTH + 20);
    cloudY2 = 65 + random(-15, 15);
  } 

  // cloud 1 — big 
  uint16_t cloudCol = tft.color565(240, 245, 255);
  sprite.fillRoundRect(cloudX1, cloudY1, 70, 22, 10, cloudCol);
  sprite.fillRoundRect(cloudX1 + 15, cloudY1 - 10, 40, 20, 10, cloudCol);

  // cloud 2 — smaller
  sprite.fillRoundRect(cloudX2, cloudY2, 50, 16, 8, cloudCol);
  sprite.fillRoundRect(cloudX2 + 10, cloudY2 - 8, 28, 16, 8, cloudCol);
}


void playRunner() {
  //get current time
  unsigned long now = millis();

  if (isDead) {
    if (now - deadTime > 1200) {
      isDead = false;
      resetRunner();
    }
    drawBackground();
    drawPlayer();
    sprite.setTextColor(TFT_RED, sky2);
    sprite.setTextSize(2);
    sprite.setCursor(WIDTH/2 - 35, HEIGHT/2 - 10);
    sprite.println("DEAD!");
    sprite.setTextColor(TFT_BLACK, sky3);
    sprite.setCursor(WIDTH/2 - 30, HEIGHT/2 + 15);
    sprite.println(int(runnerScore));
    for (int i = 0; i < MAX_OBSTACLES; i++) {
    drawObstacle(obstacles[i]);
  }
    return;
  }
  //spawn obstacle
  if (now - lastSpawnTimeO >= spawnIntervalO) {
    lastSpawnTimeO = now;
    spawnIntervalO = random(minSpawnO, maxSpawnO);
    spawnObstacle(0);
  }
  if (now - lastSpawnTimeP >= spawnIntervalP) {
    lastSpawnTimeP = now;
    spawnIntervalP = random(700, 1200);
    spawnObstacle(1);
  }

  //update score
  runnerScore += 0.1;

  applyPhysics();
  moveObstacles();
  checkCollision();
  handleJump();

  //draw background and ground
  // sprite.fillSprite(TFT_WHITE);
  drawBackground();
 
  // sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT, grey);
  //draw obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    drawObstacle(obstacles[i]);
  }

  //draw player
  drawPlayer();
  drawRunnerScore();
  sprite.fillRect(0, GROUND_Y, WIDTH, 3, TFT_BLACK);
  sprite.fillRect(0, GROUND_Y + 3, WIDTH, 12, grey);

  //debug info
  // uint16_t debug= (player.onGround) ? TFT_GREEN : TFT_RED;
  // sprite.fillRect(5, 5, 10, 10, debug);
  // sprite.setTextSize(2);
  // sprite.setCursor(25, 5);
  // sprite.println(player.velY);
  // sprite.setCursor(25, 20);
  // sprite.println(minSpawnO);
  // sprite.setCursor(25, 35);
  // sprite.println(obstacleSpeed);
}