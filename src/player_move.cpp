

#include "player_move.h"
#include "constants.h"
#include "joystick_utils.h"
#include "move_utils.h"
#include "square_utils.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>
#include <mcu-max.h>

extern State currentState;
extern int fromRow;
extern int fromCol;
extern int toRow;
extern int toCol;

extern PlayerMoveSelection currentPlayerMoveSelection;
static bool turnEvaluated = false;

void playerMove() {
  M5.Display.setTextSize(TEXT_SIZE_LARGE);

  if (!turnEvaluated) {
    mcumax_game_state gameState = mcumax_get_game_state();

    if (gameState == MCUMAX_GAME_CHECKMATE ||
        gameState == MCUMAX_GAME_STALEMATE) {
      M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
      if (gameState == MCUMAX_GAME_CHECKMATE) {
        M5.Display.drawString("Player in Checkmate!", M5.Display.width() / 2,
                              M5.Display.height() / 3);
        M5.Display.drawString("AI wins", M5.Display.width() / 2,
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
      M5.Display.drawString("Player in check", M5.Display.width() / 2,
                            M5.Display.height() / 2);
      delay(CHECK_DELAY);
      M5.Display.clear();
    }
    turnEvaluated = true;
  }

  M5.Display.drawString("Player Move", M5.Display.width() / 2,
                        M5.Display.height() / 5);
  M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
  M5.Display.drawString("->", M5.Display.width() / 2, M5.Display.height() / 2);
  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  M5.Display.drawString(String(playerRow[fromRow]), M5.Display.width() / 2 - 60,
                        M5.Display.height() / 2);
  M5.Display.drawString(String(playerCol[fromCol]), M5.Display.width() / 2 - 30,
                        M5.Display.height() / 2);

  M5.Display.drawString(String(playerRow[toRow]), M5.Display.width() / 2 + 30,
                        M5.Display.height() / 2);
  M5.Display.drawString(String(playerCol[toCol]), M5.Display.width() / 2 + 60,
                        M5.Display.height() / 2);

  if (currentPlayerMoveSelection == FROMROW) {
    M5.Display.drawRect(M5.Display.width() / 2 - 75,
                        M5.Display.height() / 2 - 15, 30, 30, WHITE);
  }
  if (currentPlayerMoveSelection == FROMCOL) {
    M5.Display.drawRect(M5.Display.width() / 2 - 45,
                        M5.Display.height() / 2 - 15, 30, 30, WHITE);
  }
  if (currentPlayerMoveSelection == TOROW) {
    M5.Display.drawRect(M5.Display.width() / 2 + 15,
                        M5.Display.height() / 2 - 15, 30, 30, WHITE);
  }
  if (currentPlayerMoveSelection == TOCOL) {
    M5.Display.drawRect(M5.Display.width() / 2 + 45,
                        M5.Display.height() / 2 - 15, 30, 30, WHITE);
  }

  if (joystick_isRight()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    if (currentPlayerMoveSelection == FROMROW) {
      currentPlayerMoveSelection = FROMCOL;
    } else if (currentPlayerMoveSelection == FROMCOL) {
      currentPlayerMoveSelection = TOROW;
    } else if (currentPlayerMoveSelection == TOROW) {
      currentPlayerMoveSelection = TOCOL;
    }
    M5.Display.clear();
  }
  if (joystick_isLeft()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    if (currentPlayerMoveSelection == TOCOL) {
      currentPlayerMoveSelection = TOROW;
    } else if (currentPlayerMoveSelection == TOROW) {
      currentPlayerMoveSelection = FROMCOL;
    } else if (currentPlayerMoveSelection == FROMCOL) {
      currentPlayerMoveSelection = FROMROW;
    }
    M5.Display.clear();
  }
  if (joystick_isUp()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    if (currentPlayerMoveSelection == FROMROW) {
      if (fromRow < 7)
        fromRow++;
    } else if (currentPlayerMoveSelection == FROMCOL) {
      if (fromCol < 7)
        fromCol++;
    } else if (currentPlayerMoveSelection == TOROW) {
      if (toRow < 7)
        toRow++;
    } else if (currentPlayerMoveSelection == TOCOL) {
      if (toCol < 7)
        toCol++;
    }
    M5.Display.clear();
  }
  if (joystick_isDown()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    if (currentPlayerMoveSelection == FROMROW) {
      if (fromRow > 0)
        fromRow--;
    } else if (currentPlayerMoveSelection == FROMCOL) {
      if (fromCol > 0)
        fromCol--;
    } else if (currentPlayerMoveSelection == TOROW) {
      if (toRow > 0)
        toRow--;
    } else if (currentPlayerMoveSelection == TOCOL) {
      if (toCol > 0)
        toCol--;
    }
    M5.Display.clear();
  }

  if (joystick_isButtonPressed()) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
    M5.Display.clear();
    String fromSquareStr = get_square_str(fromRow, fromCol);
    String toSquareStr = get_square_str(toRow, toCol);
    mcumax_move move = (mcumax_move){
        get_square((char *)fromSquareStr.c_str()),
        get_square((char *)toSquareStr.c_str()),
    };
    bool promotion = is_promotion(move);
    if (mcumax_play_move(move)) {
      M5.Display.clear();
      if (promotion) {
        M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
        M5.Display.drawString("Pawn promoted to Queen", M5.Display.width() / 2,
                              M5.Display.height() / 2);
        delay(CHECK_DELAY);
        M5.Display.clear();
      }
      fromRow = 0;
      fromCol = 0;
      toRow = 0;
      toCol = 0;
      currentPlayerMoveSelection = FROMROW;
      turnEvaluated = false;
      currentState = AIMOVE;
    } else {
      M5.Display.clear();
      M5.Display.drawString("Invalid Move", M5.Display.width() / 2,
                            M5.Display.height() / 2);
      delay(INVALID_MOVE_DELAY);
      currentState = PLAYERMOVE;
      M5.Display.clear();
    }
  }
}
