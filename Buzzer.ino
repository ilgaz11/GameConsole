#include "Globals.h"

unsigned long buzzerEndTime = 0;
int buzzerChannel = 0;

void buzzerSetup() {
  ledcAttach(BUZZER_PIN, 2000, 8);
}

void playTone(int frequency, int duration) {
  if (soundVal == -1) return;
  frequency += random(-15, 15);

  ledcWriteTone(BUZZER_PIN, frequency);
  buzzerEndTime = millis() + duration;
}

void updateBuzzer() {
  if (millis() > buzzerEndTime) {
    ledcWriteTone(BUZZER_PIN, 0);
  }
}