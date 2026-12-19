#include "menu.h"
#include "ai_move.h"
#include "battery.h"
#include "board_view.h"
#include "constants.h"
#include "joystick_utils.h"
#include "sound.h"
#include "state.h"
#include <Arduino.h>
#include <M5Unified.h>

extern State currentState;

enum MenuItem {
  RESUME,
  SHOW_BOARD,
  LAST_AI_MOVE,
  SOUND,
  BRIGHTNESS,
  NEW_GAME,
  MENU_ITEM_COUNT
};
enum MenuScreen { LIST, BOARD, LAST_MOVE, CONFIRM };

static State previousState = PLAYERMOVE;
static MenuScreen menuScreen = LIST;
static int selectedItem = RESUME;
static bool needsDraw = false;
static uint8_t savedVolume = 0;

// Screen brightness in percent. Never 0, which would leave a black screen
const int BRIGHTNESS_STEP = 10;
static int brightness = 50;

void menu_apply_brightness() {
  M5.Display.setBrightness(brightness * 255 / 100);
}

static void changeBrightness(int step) {
  int value = constrain(brightness + step, BRIGHTNESS_STEP, 100);
  if (value != brightness) {
    brightness = value;
    menu_apply_brightness();
    beep();
    needsDraw = true;
  }
}

static void show(MenuScreen screen) {
  menuScreen = screen;
  needsDraw = true;
}

static void resume() {
  screen_clear();
  currentState = previousState;
  // AiMove only draws once: put its screen back
  if (previousState == AIMOVE && ai_move_on_screen()) {
    ai_draw_last_move();
  }
}

static void drawList() {
  String light = "Light: " + String(brightness) + "%";
  const char *labels[MENU_ITEM_COUNT] = {
      "Resume",       "Show board",
      "Last AI move", M5.Speaker.getVolume() > 0 ? "Sound: On" : "Sound: Off",
      light.c_str(),  "New game"};

  M5.Display.setTextSize(TEXT_SIZE_LARGE);
  M5.Display.setTextDatum(middle_left);
  for (int i = 0; i < MENU_ITEM_COUNT; i++) {
    int y = 22 + i * 20;
    if (i == selectedItem) {
      M5.Display.drawString(">", 30, y);
    }
    M5.Display.drawString(labels[i], 52, y);
  }
  M5.Display.setTextDatum(middle_center);
}

static void draw() {
  int x = M5.Display.width() / 2;
  screen_clear();

  if (menuScreen == LIST) {
    drawList();
  } else if (menuScreen == BOARD) {
    draw_board();
  } else if (menuScreen == CONFIRM) {
    M5.Display.setTextSize(TEXT_SIZE_LARGE);
    M5.Display.drawString("New game?", x, M5.Display.height() / 3);
    M5.Display.setTextSize(TEXT_SIZE_MEDIUM);
    M5.Display.drawString("Press to confirm", x, 2 * M5.Display.height() / 3);
  } else if (ai_has_last_move()) {
    ai_draw_last_move();
  } else {
    M5.Display.setTextSize(TEXT_SIZE_LARGE);
    M5.Display.drawString("No AI move yet", x, M5.Display.height() / 2);
  }
}

static void toggleSound() {
  if (M5.Speaker.getVolume() > 0) {
    savedVolume = M5.Speaker.getVolume();
    M5.Speaker.setVolume(0);
  } else {
    M5.Speaker.setVolume(savedVolume);
  }
}

static void select() {
  switch (selectedItem) {
  case RESUME:
    resume();
    break;
  case SHOW_BOARD:
    show(BOARD);
    break;
  case LAST_AI_MOVE:
    show(LAST_MOVE);
    break;
  case SOUND:
    toggleSound();
    show(LIST);
    break;
  case NEW_GAME:
    show(CONFIRM);
    break;
  }
}

void menu_button_b() {
  if (currentState == PLAYERMOVE || currentState == AIMOVE) {
    previousState = currentState;
    currentState = MENU;
    selectedItem = RESUME;
    show(LIST);
  } else if (currentState == MENU) {
    if (menuScreen == CONFIRM) {
      show(LIST);
    } else {
      resume();
    }
  }
}

void menu() {
  bool pressed = joystick_isButtonPressed();

  if (menuScreen == LIST) {
    if (joystick_isUp() && selectedItem > 0) {
      beep();
      selectedItem--;
      needsDraw = true;
    }
    if (joystick_isDown() && selectedItem < MENU_ITEM_COUNT - 1) {
      beep();
      selectedItem++;
      needsDraw = true;
    }
    if (selectedItem == BRIGHTNESS) {
      // Adjusted with left and right only
      if (joystick_isLeft()) {
        changeBrightness(-BRIGHTNESS_STEP);
      }
      if (joystick_isRight()) {
        changeBrightness(BRIGHTNESS_STEP);
      }
    } else if (pressed) {
      select();
      beep();
    }
  } else if ((menuScreen == BOARD || menuScreen == LAST_MOVE) && pressed) {
    beep();
    show(LIST);
  } else if (menuScreen == CONFIRM) {
    if (pressed) {
      beep();
      screen_clear();
      currentState = INIT;
    } else if (joystick_isLeft()) {
      beep();
      show(LIST);
    }
  }

  if (currentState == MENU && needsDraw) {
    draw();
    needsDraw = false;
  }
}
