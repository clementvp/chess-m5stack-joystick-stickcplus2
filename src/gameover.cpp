#include "gameover.h"
#include "constants.h"
#include "joystick_utils.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>

extern State currentState;

void gameOver() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  M5.Display.drawString("Game Over", M5.Display.width() / 2,
                        M5.Display.height() / 2);
  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    M5.Display.clear();
    currentState = INIT;
  }
}
