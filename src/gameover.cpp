#include "gameover.h"
#include "battery.h"
#include "constants.h"
#include "joystick_utils.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>
#include <mcu-max.h>

extern State currentState;
extern int selectedColor;

static bool resultDisplayed = false;

// No move is played after the end: the side to move is the one that lost
static void drawResult() {
  mcumax_game_state gameState = mcumax_get_game_state();
  int x = M5.Display.width() / 2;

  if (gameState == MCUMAX_GAME_CHECKMATE) {
    bool playerLost = mcumax_get_current_side() == selectedColor;
    M5.Display.drawString("Checkmate!", x, M5.Display.height() / 3);
    M5.Display.drawString(playerLost ? "AI wins" : "Player wins", x,
                          2 * M5.Display.height() / 3);
  } else if (gameState == MCUMAX_GAME_STALEMATE) {
    M5.Display.drawString("Stalemate", x, M5.Display.height() / 3);
    M5.Display.drawString("Draw", x, 2 * M5.Display.height() / 3);
  } else {
    M5.Display.drawString("Game Over", x, M5.Display.height() / 2);
  }
}

void gameOver() {
  if (!resultDisplayed) {
    M5.Display.setTextSize(TEXT_SIZE_LARGE);
    drawResult();
    resultDisplayed = true;
  }

  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    screen_clear();
    resultDisplayed = false;
    currentState = INIT;
  }
}
