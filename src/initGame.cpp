#include "initGame.h"
#include "battery.h"
#include "constants.h"
#include "joystick_utils.h"

#include "state.h"
#include <M5Unified.h>
#include <mcu-max.h>

extern State currentState;

void initGame() {
  mcumax_init();
  M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
  M5.Display.drawString("M5 Chess", M5.Display.width() / 2,
                        M5.Display.height() / 3);
  M5.Display.setTextSize(TEXT_SIZE_SMALL);
  M5.Display.drawString("Press BTN Joystick for new game",
                        M5.Display.width() / 2, M5.Display.height() / 2);
  M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    screen_clear();
    currentState = CHOOSECOLOR;
  }
}
