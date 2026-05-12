#pragma once

struct Rect {
  int x, y, w, h;
};

struct Obstacle {
  Rect bounds;
  int type;
  bool active;
  uint16_t colour;
};

struct Player {
  Rect body;
  float velY;
  bool onGround;
  uint16_t colour;
};