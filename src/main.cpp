
#include "Wire.h"
#include "ai_move.h"
#include "battery.h"
#include "chooseColor.h"
#include "chooseDifficulty.h"
#include "constants.h"
#include "gameover.h"
#include "inGame.h"
#include "initGame.h"
#include "joystick_utils.h"
#include "menu.h"
#include "player_move.h"
#include "square_utils.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>

int currentIndexDifficulty = 0;
int mcu_nodes = difficulty_levels[0].node_max;
int mcu_depth = difficulty_levels[0].depth_max;
State currentState = INIT;
int selectedColor = MCUMAX_WHITE;
PlayerMoveSelection currentPlayerMoveSelection = FROMROW;
int fromRow = 0;
int fromCol = 0;
int toRow = 0;
int toCol = 0;
mcumax_move move;

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  // The joystick hat lands on different pins depending on the board
  if (M5.getBoard() == m5::board_t::board_M5StickS3) {
    Wire.begin(8, 0, 100000UL);
    // Quieter than the Plus2 by default. M5Stack advises staying under 75%
    // (191) on battery to avoid reboots
    M5.Speaker.setVolume(180);
  } else {
    Wire.begin(0, 26, 100000UL);
  }
  M5.Display.setRotation(3);
  menu_apply_brightness();
  M5.Display.setTextColor(WHITE);
  M5.Display.setTextDatum(middle_center);
  screen_clear();
}

void loop() {
  M5.update();
  joystick_update();

  if (M5.BtnA.wasDoubleClicked()) {
    ESP.restart();
  }

  if (M5.BtnB.wasClicked()) {
    menu_button_b();
  }

  switch (currentState) {
  case INIT:
    initGame();
    break;
  case CHOOSECOLOR:
    chooseColor();
    break;
  case CHOOSEDIFFICULTY:
    chooseDifficulty();
    break;
  case INGAME:
    inGame();
    break;
  case PLAYERMOVE:
    playerMove();
    break;
  case AIMOVE:
    AiMove();
    break;
  case GAMEOVER:
    gameOver();
    break;
  case MENU:
    menu();
    break;
  }

  battery_update();
  joystick_save_prev();
}
