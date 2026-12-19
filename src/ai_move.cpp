
#include "ai_move.h"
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

void AiMove() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);

  if (!aiMoveDisplayed) {
    mcumax_game_state gameState = mcumax_get_game_state();

    if (gameState == MCUMAX_GAME_CHECKMATE ||
        gameState == MCUMAX_GAME_STALEMATE) {
      M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
      if (gameState == MCUMAX_GAME_CHECKMATE) {
        M5.Display.drawString("AI in Checkmate!", M5.Display.width() / 2,
                              M5.Display.height() / 3);
        M5.Display.drawString("Player wins", M5.Display.width() / 2,
                              M5.Display.height() / 2);
      } else {
        M5.Display.drawString("Stalemate - Draw", M5.Display.width() / 2,
                              M5.Display.height() / 2);
      }
      delay(CHECK_DELAY);
      M5.Display.clear();
      currentState = GAMEOVER;
      return;
    }

    if (gameState == MCUMAX_GAME_CHECK) {
      M5.Display.drawString("AI in check", M5.Display.width() / 2,
                            M5.Display.height() / 2);
      delay(CHECK_DELAY);
    }

    M5.Display.clear();
    M5.Display.drawString("AI is thinking...", M5.Display.width() / 2,
                          M5.Display.height() / 3);

    mcumax_move move = mcumax_search_best_move(mcu_nodes, mcu_depth);
    if (move.from == MCUMAX_SQUARE_INVALID) {
      currentState = GAMEOVER;
      return;
    }
    bool promotion = is_promotion(move);
    mcumax_play_move(move);
    M5.Display.clear();
    print_move(move);
    if (promotion) {
      M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
      M5.Display.drawString("Pawn promoted to Queen", M5.Display.width() / 2,
                            4 * M5.Display.height() / 5);
    }
    aiMoveDisplayed = true;
  }
  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    M5.Display.clear();
    aiMoveDisplayed = false;
    currentState = PLAYERMOVE;
  }
}
