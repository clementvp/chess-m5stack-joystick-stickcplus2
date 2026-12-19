
#include "ai_move.h"
#include "M5StickCPlus2.h"
#include "constants.h"
#include "joystick_utils.h"
#include "move_utils.h"
#include "square_utils.h"
#include "state.h"
#include <Arduino.h>
#include <mcu-max.h>

extern State currentState;
extern int mcu_nodes;
extern int mcu_depth;

static bool aiMoveDisplayed = false;

void AiMove() {
  StickCP2.Display.setTextSize(TEXT_SIZE_LARGE);

  if (!aiMoveDisplayed) {
    mcumax_game_state gameState = mcumax_get_game_state();

    if (gameState == MCUMAX_GAME_CHECKMATE ||
        gameState == MCUMAX_GAME_STALEMATE) {
      StickCP2.Display.setTextSize(TEXT_SIZE_MEDIUM);
      if (gameState == MCUMAX_GAME_CHECKMATE) {
        StickCP2.Display.drawString("AI in Checkmate!",
                                    StickCP2.Display.width() / 2,
                                    StickCP2.Display.height() / 3);
        StickCP2.Display.drawString("Player wins",
                                    StickCP2.Display.width() / 2,
                                    StickCP2.Display.height() / 2);
      } else {
        StickCP2.Display.drawString("Stalemate - Draw",
                                    StickCP2.Display.width() / 2,
                                    StickCP2.Display.height() / 2);
      }
      delay(CHECK_DELAY);
      StickCP2.Display.clear();
      currentState = GAMEOVER;
      return;
    }

    if (gameState == MCUMAX_GAME_CHECK) {
      StickCP2.Display.drawString("AI in check", StickCP2.Display.width() / 2,
                                  StickCP2.Display.height() / 2);
      delay(CHECK_DELAY);
    }

    StickCP2.Display.clear();
    StickCP2.Display.drawString("AI is thinking...",
                                StickCP2.Display.width() / 2,
                                StickCP2.Display.height() / 3);

    mcumax_move move = mcumax_search_best_move(mcu_nodes, mcu_depth);
    if (move.from == MCUMAX_SQUARE_INVALID) {
      currentState = GAMEOVER;
      return;
    }
    mcumax_play_move(move);
    StickCP2.Display.clear();
    print_move(move);
    aiMoveDisplayed = true;
  }
  if (joystick_isButtonPressed()) {
    StickCP2.Speaker.tone(TONE_FREQ, TONE_DURATION);
    StickCP2.Display.clear();
    aiMoveDisplayed = false;
    currentState = PLAYERMOVE;
  }
}
