#include "battery.h"
#include <Arduino.h>
#include <M5Unified.h>

const uint32_t BATTERY_REFRESH_MS = 10000;
const int LOW_BATTERY_LEVEL = 20;

// Top right corner: [charging mark] [icon] [percentage]
const int TEXT_WIDTH = 24; // "100%" at text size 1
const int ICON_WIDTH = 22;
const int ICON_HEIGHT = 10;
const int ICON_Y = 3;

static int batteryLevel = -1;
static bool batteryCharging = false;
static uint32_t lastRead = 0;

static void readBattery() {
  batteryLevel = M5.Power.getBatteryLevel();
  // Boards that cannot tell report "unknown"
  batteryCharging =
      M5.Power.isCharging() == m5::Power_Class::is_charging_t::is_charging;
  lastRead = millis();
}

static void drawBattery() {
  int right = M5.Display.width() - 2;
  int iconX = right - TEXT_WIDTH - 6 - ICON_WIDTH;
  bool low = batteryLevel >= 0 && batteryLevel < LOW_BATTERY_LEVEL;
  uint16_t color = low ? TFT_RED : TFT_WHITE;

  auto style = M5.Display.getTextStyle();
  M5.Display.fillRect(iconX - 10, 0, right - iconX + 10, ICON_Y + ICON_HEIGHT,
                      TFT_BLACK);

  M5.Display.drawRect(iconX, ICON_Y, ICON_WIDTH, ICON_HEIGHT, color);
  M5.Display.fillRect(iconX + ICON_WIDTH, ICON_Y + 3, 2, ICON_HEIGHT - 6,
                      color);
  if (batteryLevel > 0) {
    M5.Display.fillRect(iconX + 2, ICON_Y + 2,
                        (ICON_WIDTH - 4) * batteryLevel / 100, ICON_HEIGHT - 4,
                        color);
  }
  if (batteryCharging) {
    int x = iconX - 7;
    M5.Display.fillTriangle(x + 3, ICON_Y, x, ICON_Y + 5, x + 3, ICON_Y + 5,
                            TFT_YELLOW);
    M5.Display.fillTriangle(x + 2, ICON_Y + 4, x + 5, ICON_Y + 4, x + 2,
                            ICON_Y + 9, TFT_YELLOW);
  }

  M5.Display.setTextSize(1);
  M5.Display.setTextDatum(middle_right);
  M5.Display.setTextColor(color);
  M5.Display.drawString(batteryLevel < 0 ? String("--")
                                         : String(batteryLevel) + "%",
                        right, ICON_Y + ICON_HEIGHT / 2);
  M5.Display.setTextStyle(style);
}

void screen_clear() {
  M5.Display.clear();
  if (lastRead == 0) {
    readBattery();
  }
  drawBattery();
}

void battery_update() {
  if (millis() - lastRead >= BATTERY_REFRESH_MS) {
    readBattery();
    drawBattery();
  }
}
