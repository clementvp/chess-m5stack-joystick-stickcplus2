#include "chooseColor.h"
#include "battery.h"
#include "constants.h"
#include "joystick_utils.h"
#include "mcu-max.h"
#include "state.h"
#include <M5Unified.h>

extern int selectedColor;
extern State currentState;

void chooseColor() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  M5.Display.drawString("Choose Color", M5.Display.width() / 2,
                        M5.Display.height() / 5);

  M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
  M5.Display.drawCenterString("White", M5.Display.width() / 4,
                              M5.Display.height() / 2);
  M5.Display.drawCenterString("Black", 3 * M5.Display.width() / 4,
                              M5.Display.height() / 2);
  if (selectedColor == MCUMAX_WHITE) {
    M5.Display.drawRect(M5.Display.width() / 4 - 40,
                        M5.Display.height() / 2 - 20, 80, 60, WHITE);
  } else {
    M5.Display.drawRect(3 * M5.Display.width() / 4 - 40,
                        M5.Display.height() / 2 - 20, 80, 60, WHITE);
  }

  if (joystick_isLeft()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    selectedColor = MCUMAX_WHITE;
    screen_clear();
  }
  if (joystick_isRight()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    selectedColor = MCUMAX_BLACK;
    screen_clear();
  }

  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    screen_clear();
    currentState = CHOOSEDIFFICULTY;
  }
}
