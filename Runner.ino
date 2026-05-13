#include "Globals.h"

//GAME VARIABLES
const int GROUND_Y = 210;
const float GRAVITY = 3.5;
unsigned long lastSpawnTimeO = 0;
int spawnIntervalO = 2000;
int minSpawnO = 1000;
int maxSpawnO = 1600;

unsigned long lastSpawnTimeP = 0;
int spawnIntervalP = 12000;

float runnerScore = 0;


//COLOURS
uint16_t grey = tft.color565(110, 110, 110);
uint16_t pColour = tft.color565(250, 250, 40);
uint16_t platColour = tft.color565(153, 76, 10);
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
int jump_speed = 15;
int jump_extra = 2;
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
        int height = random(20, 60);
        obstacles[i].bounds = {WIDTH, GROUND_Y - height, random(20, 55), height};
      } else {
        //spawn platform
        obstacles[i].colour = platColour;
        obstacles[i].type = 1;
        obstacles[i].bounds = {WIDTH, random(120, 175), random(50, 120), 12};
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
    jumping = true;
  } else if (buttonA == LOW && jumping) {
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
          playTone(200, 100);
          resetRunner();
        }
        
      }
    }
  }
}

void drawRunnerScore() {
  sprite.setTextColor(TFT_BLACK, sky1);
  sprite.setTextSize(3);
  sprite.setCursor(WIDTH - 70, 10);
  sprite.println(int(runnerScore));

}

void drawBackground() {
  sprite.fillRect(0, 0, WIDTH, GROUND_Y/3, sky1);
  sprite.fillRect(0, GROUND_Y/3, WIDTH, GROUND_Y/3, sky2);
  sprite.fillRect(0, GROUND_Y/3 * 2, WIDTH, GROUND_Y/3, sky3);
  sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT - GROUND_Y, grey);

  // for (int x = groundOffset; x < WIDTH; x += 60) {
  // sprite.fillRect(x, GROUND_Y + 10, 8, 4, tft.color565(90, 90, 65));
  // }
}


void playRunner() {
  //get current time
  unsigned long now = millis();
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
  uint16_t debug= (player.onGround) ? TFT_GREEN : TFT_RED;
  sprite.fillRect(5, 5, 10, 10, debug);


  // sprite.setTextSize(2);
  // sprite.setCursor(25, 5);
  // sprite.println(player.velY);
  // sprite.setCursor(25, 20);
  // sprite.println(minSpawnO);
  // sprite.setCursor(25, 35);
  // sprite.println(obstacleSpeed);
}