#include "chooseDifficulty.h"
#include "battery.h"
#include "constants.h"
#include "joystick_utils.h"
#include "state.h"
#include <M5Unified.h>

extern int currentIndexDifficulty;
extern int mcu_nodes;
extern int mcu_depth;
extern State currentState;

void chooseDifficulty() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  M5.Display.drawString("Choose Difficulty", M5.Display.width() / 2,
                        M5.Display.height() / 5);
  M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
  M5.Display.drawCenterString(
      String("Level: ") +
          String(difficulty_levels[currentIndexDifficulty].level),
      M5.Display.width() / 2, M5.Display.height() / 2);

  if (joystick_isDown()) {
    if (currentIndexDifficulty > 0) {
      M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
      currentIndexDifficulty--;
      screen_clear();
    }
  }
  if (joystick_isUp()) {
    if (currentIndexDifficulty < 19) {
      M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
      currentIndexDifficulty++;
      screen_clear();
    }
  }
  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    screen_clear();
    mcu_nodes = difficulty_levels[currentIndexDifficulty].node_max;
    mcu_depth = difficulty_levels[currentIndexDifficulty].depth_max;
    currentState = INGAME;
  }
}
