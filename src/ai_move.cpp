
#include "ai_move.h"
#include "battery.h"
#include "constants.h"
#include "joystick_utils.h"
#include "move_utils.h"
#include "square_utils.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>
#include <mcu-max.h>

extern State currentState;
extern int mcu_nodes;
extern int mcu_depth;

static bool aiMoveDisplayed = false;
static bool hasLastMove = false;
static mcumax_move lastMove;
static bool lastMoveWasPromotion = false;

void ai_reset() {
  aiMoveDisplayed = false;
  hasLastMove = false;
}

bool ai_has_last_move() { return hasLastMove; }

bool ai_move_on_screen() { return aiMoveDisplayed; }

void ai_draw_last_move() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  print_move(lastMove);
  if (lastMoveWasPromotion) {
    M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
    M5.Display.drawString("Pawn promoted to Queen", M5.Display.width() / 2,
                          4 * M5.Display.height() / 5);
  }
}

void AiMove() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);

  if (!aiMoveDisplayed) {
    mcumax_game_state gameState = mcumax_get_game_state();

    if (gameState == MCUMAX_GAME_CHECKMATE ||
        gameState == MCUMAX_GAME_STALEMATE) {
      currentState = GAMEOVER;
      return;
    }

    if (gameState == MCUMAX_GAME_CHECK) {
      M5.Display.drawString("AI in check", M5.Display.width() / 2,
                            M5.Display.height() / 2);
      delay(CHECK_DELAY);
    }

    screen_clear();
    M5.Display.drawString("AI is thinking...", M5.Display.width() / 2,
                          M5.Display.height() / 3);

    mcumax_move move = mcumax_search_best_move(mcu_nodes, mcu_depth);
    if (move.from == MCUMAX_SQUARE_INVALID) {
      currentState = GAMEOVER;
      return;
    }
    lastMove = move;
    lastMoveWasPromotion = is_promotion(move);
    hasLastMove = true;
    mcumax_play_move(move);
    screen_clear();
    ai_draw_last_move();
    aiMoveDisplayed = true;
  }
  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    screen_clear();
    aiMoveDisplayed = false;
    currentState = PLAYERMOVE;
  }
}
