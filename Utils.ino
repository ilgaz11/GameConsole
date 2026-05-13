#include "Globals.h"
#include "Icons.h"

void drawIcon(const uint16_t* icon, int x, int y, uint16_t colour) {
  for (int row = 0; row < ICON_H; row++) {
    for (int col = 0; col < ICON_W; col++) {
      if (icon[row * ICON_W + col] == 1) {
        sprite.fillRect(x + col * 2, y + row * 2, 2, 2, colour);
      }
    }
  }
}
