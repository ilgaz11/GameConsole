#include "Globals.h"

//GAME VARIABLES
const int GROUND_Y = 210;
const float GRAVITY = 4.6;
int distanceToNext = 300;   // pixels until the next obstacle
int lastBeepScore = 0;
bool ducking = false;

// joystick (read in the main loop)
extern int joyX;
const int DUCK_THRESHOLD = 3000;   // centre is about 2048

float runnerScore = 0;

float cubeAngle = 0;   // visual spin only

bool isDead = false;
unsigned long deadTime = 0;


//COLOURS
uint16_t bgColour     = tft.color565(20, 22, 48);
uint16_t gridColour   = tft.color565(36, 40, 80);
uint16_t floorColour  = tft.color565(12, 13, 30);
uint16_t lineColour   = tft.color565(0, 220, 255);
uint16_t pColour      = tft.color565(250, 210, 0);
uint16_t hazardColour = tft.color565(255, 60, 120);
uint16_t flyerColour  = tft.color565(170, 110, 255);
uint16_t barColour    = tft.color565(255, 140, 0);


//OBSTACLES VARIABLES
const int MAX_OBSTACLES = 8;
Obstacle obstacles[MAX_OBSTACLES];
float obstacleSpeed = 11.0;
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

// choice 0 = spikes on the ground, 1 = flyer, 2 = duck bar
void spawnObstacle(int choice) {
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacles[i].active) {
      obstacles[i].type = choice;
      if (choice == 0) {
        obstacles[i].colour = hazardColour;
        int count = random(1, 4);        // 1 to 3 spikes
        int height = random(28, 45);
        obstacles[i].bounds = {WIDTH, GROUND_Y - height, count * 16, height};
      } else if (choice == 2) {
        // hangs from the top: too tall to jump, so duck under it
        obstacles[i].colour = barColour;
        obstacles[i].bounds = {WIDTH, 0, 30, 194};
      } else {
        obstacles[i].colour = flyerColour;
        // low: jump it | middle: duck (or jump) | high: stay on the ground
        const int heights[3] = {190, 176, 138};
        int lane = random(0, 3);
        obstacles[i].bounds = {WIDTH, heights[lane], 28, lane == 0 ? 18 : 20};
      }
      obstacles[i].active = true;
      return;
    }
  }
}

void drawRotatedSquare(float cx, float cy, float r, float deg, uint16_t colour);

void drawObstacle(Obstacle ob) {
  if (!ob.active) return;
  if (ob.type == 0) {
    for (int x = ob.bounds.x; x < ob.bounds.x + ob.bounds.w; x += 16) {
      sprite.fillTriangle(x, GROUND_Y, x + 8, ob.bounds.y, x + 15, GROUND_Y, ob.colour);
    }
  } else if (ob.type == 2) {
    int bottom = ob.bounds.y + ob.bounds.h;
    sprite.fillRect(ob.bounds.x, ob.bounds.y, ob.bounds.w, ob.bounds.h, ob.colour);
    sprite.fillRect(ob.bounds.x + 3, ob.bounds.y, ob.bounds.w - 6, ob.bounds.h - 14, floorColour);
    // arrow pointing down: duck!
    int mid = ob.bounds.x + ob.bounds.w / 2;
    sprite.fillTriangle(mid - 9, bottom - 32, mid + 9, bottom - 32, mid, bottom - 20, ob.colour);
  } else {
    // spinning saw with little speed lines behind it
    int cx = ob.bounds.x + ob.bounds.w / 2;
    int cy = ob.bounds.y + ob.bounds.h / 2;
    float spin = (ob.bounds.x * 4) % 90;
    drawRotatedSquare(cx, cy, 9, spin, ob.colour);
    drawRotatedSquare(cx, cy, 9, spin + 45, ob.colour);
    sprite.fillCircle(cx, cy, 4, TFT_WHITE);
    sprite.drawFastHLine(cx + 16, cy - 5, 10, ob.colour);
    sprite.drawFastHLine(cx + 16, cy + 5, 10, ob.colour);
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
  cubeAngle = 0;
  ducking = false;
  lastBeepScore = 0;

  //reset obstacle variables
  obstacleSpeed = 11;
  distanceToNext = 300;

  //reset obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacles[i].active = false;
  }
}

// square of half-width r, rotated about (cx, cy)
void drawRotatedSquare(float cx, float cy, float r, float deg, uint16_t colour) {
  float a = deg * DEG_TO_RAD;
  float c = cos(a) * r;
  float s = sin(a) * r;
  int x0 = round(cx - c + s), y0 = round(cy - s - c);
  int x1 = round(cx + c + s), y1 = round(cy + s - c);
  int x2 = round(cx + c - s), y2 = round(cy + s + c);
  int x3 = round(cx - c - s), y3 = round(cy - s + c);
  sprite.fillTriangle(x0, y0, x1, y1, x2, y2, colour);
  sprite.fillTriangle(x0, y0, x2, y2, x3, y3, colour);
}

void drawPlayer() {
  // spin in the air, snap flat on landing
  if (!isDead) {
    if (player.onGround) cubeAngle = round(cubeAngle / 90.0) * 90;
    else cubeAngle += 15;
    if (cubeAngle >= 360) cubeAngle -= 360;
  }

  float cx = player.body.x + player.body.w / 2.0;
  // never draw below the floor on the landing frame
  float cy = min((int)player.body.y, player_gnd) + player.body.h / 2.0;

  if (ducking && player.onGround) {
    // squashed flat
    sprite.fillRect(player.body.x - 2, GROUND_Y - 13, 29, 13, TFT_WHITE);
    sprite.fillRect(player.body.x, GROUND_Y - 11, 25, 9, player.colour);
    sprite.fillRect(player.body.x + 9, GROUND_Y - 9, 7, 5, bgColour);
    return;
  }

  drawRotatedSquare(cx, cy, 12, cubeAngle, TFT_WHITE);      // outline
  drawRotatedSquare(cx, cy, 10, cubeAngle, player.colour);  // body
  drawRotatedSquare(cx, cy, 4, cubeAngle, bgColour);        // centre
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
  ducking = joyX > DUCK_THRESHOLD;
  if (player.onGround && buttonA == LOW) {
    player.velY = -jump_speed;
    player.onGround = false;
    jumping = true;
  } else if (buttonA == LOW && jumping && player.velY < 0) {
    player.velY -= jump_extra;
  } else {
    jumping = false;
  }

  // holding down in the air drops you faster
  if (ducking && !player.onGround) player.velY += 4;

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
  if (obstacleSpeed < 16.) obstacleSpeed += 0.004;
  groundOffset = (groundOffset + int(obstacleSpeed)) % 20;
}

void checkCollision() {
  Rect me = player.body;
  if (ducking && player.onGround) {
    me.y += 12;
    me.h -= 12;
  }

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!obstacles[i].active) continue;

    // hitbox is a bit smaller than the drawing, so near misses feel fair
    Rect hit = obstacles[i].bounds;
    hit.x += 3; hit.y += 3; hit.w -= 6; hit.h -= 6;

    if (overlaps(me, hit)) {
      isDead = true;
      deadTime = millis();
      player.colour = TFT_RED;
      playTone(200, 300);
      return;
    }
  }
}

void drawRunnerScore() {
  // speed bar
  // int barWidth = map(obstacleSpeed * 10, 90, 160, 0, 60);
  // sprite.fillRect(WIDTH - 70, 8, 60, 6, tft.color565(50, 50, 70));
  // sprite.fillRect(WIDTH - 70, 8, barWidth, 6, tft.color565(255, 180, 0));
  // one beep every 10 points
  if (int(runnerScore) >= lastBeepScore + 10) {
    lastBeepScore += 10;
    playTone(700, 10);
  }

  // score
  sprite.setTextColor(TFT_WHITE, bgColour);
  sprite.setTextSize(2);
  sprite.setCursor(WIDTH - 70, 18);
  sprite.print(int(runnerScore));

  // high score small
  sprite.setTextSize(1);
  sprite.setTextColor(lineColour, bgColour);
  sprite.setCursor(WIDTH - 70, 35);
  sprite.print("HI:");
  sprite.print(highScores[2]);
}

void drawFloor() {
  sprite.fillRect(0, GROUND_Y, WIDTH, HEIGHT - GROUND_Y, floorColour);
  sprite.fillRect(0, GROUND_Y, WIDTH, 2, lineColour);
}

void drawBackground() {
  sprite.fillRect(0, 0, WIDTH, GROUND_Y, bgColour);

  // scrolling grid
  for (int x = -groundOffset; x < WIDTH; x += 20) {
    sprite.drawFastVLine(x, 0, GROUND_Y, gridColour);
  }
  for (int y = GROUND_Y - 20; y > 0; y -= 20) {
    sprite.drawFastHLine(0, y, WIDTH, gridColour);
  }

  drawFloor();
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
    for (int i = 0; i < MAX_OBSTACLES; i++) {
    drawObstacle(obstacles[i]);
  }
    sprite.setTextColor(hazardColour, bgColour);
    sprite.setTextSize(2);
    sprite.setCursor(WIDTH/2 - 35, HEIGHT/2 - 10);
    sprite.println("DEAD!");
    sprite.setTextColor(TFT_WHITE, bgColour);
    sprite.setCursor(WIDTH/2 - 30, HEIGHT/2 + 15);
    sprite.println(int(runnerScore));
    return;
  }
  // spawn by distance, so the gap grows with speed and always fits a jump
  distanceToNext -= int(obstacleSpeed);
  if (distanceToNext <= 0) {
    int type = 0;                       // spikes
    if (runnerScore > 10) {
      int roll = random(0, 100);
      if (roll < 25) type = 1;          // saw
      else if (roll < 45) type = 2;     // duck bar
    }
    spawnObstacle(type);
    distanceToNext = int(obstacleSpeed) * random(18, 25);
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
  drawFloor();  // redraw so nothing overlaps the floor

  //debug info
  // uint16_t debug= (player.onGround) ? TFT_GREEN : TFT_RED;
  // sprite.fillRect(5, 5, 10, 10, debug);
  // sprite.setTextSize(2);
  // sprite.setCursor(25, 5);
  // sprite.println(player.velY);
  // sprite.setCursor(25, 35);
  // sprite.println(obstacleSpeed);
}