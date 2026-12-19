#include "board_view.h"
#include <Arduino.h>
#include <M5Unified.h>
#include <mcu-max.h>

extern int selectedColor;

const int CELL = 15;
const int ICON_SIZE = 13;
const int BOARD_LEFT = 50;
const int BOARD_TOP = 3;

// One bit per pixel, leftmost pixel in bit 12, in the order of the mcu-max
// piece types
static const uint16_t ICONS[6][ICON_SIZE] = {
    // Pawn
    {0x0000, 0x0000, 0x00E0, 0x01F0, 0x01F0, 0x00E0, 0x01F0, 0x00E0, 0x00E0,
     0x01F0, 0x03F8, 0x07FC, 0x07FC},
    // Knight
    {0x00A0, 0x00E0, 0x01F0, 0x0378, 0x07F8, 0x0FF8, 0x0F7C, 0x067C, 0x00F8,
     0x01F8, 0x03F8, 0x07FC, 0x07FC},
    // Bishop
    {0x0040, 0x00E0, 0x0040, 0x00D0, 0x01B8, 0x0178, 0x01F8, 0x00F0, 0x0060,
     0x01F8, 0x00F0, 0x07FC, 0x0FFE},
    // Rook
    {0x0000, 0x06EC, 0x06EC, 0x07FC, 0x03F8, 0x01F0, 0x01F0, 0x01F0, 0x01F0,
     0x03F8, 0x07FC, 0x0FFE, 0x0FFE},
    // Queen
    {0x0842, 0x1CE7, 0x0842, 0x0CE6, 0x0EEE, 0x07FC, 0x07FC, 0x03F8, 0x01F0,
     0x03F8, 0x01F0, 0x07FC, 0x0FFE},
    // King
    {0x0040, 0x0040, 0x01F0, 0x0040, 0x0040, 0x075C, 0x0F5E, 0x0FFE, 0x07FC,
     0x03F8, 0x03F8, 0x07FC, 0x0FFE},
};

static bool isSet(const uint16_t *icon, int x, int y) {
  if (x < 0 || x >= ICON_SIZE || y < 0 || y >= ICON_SIZE) {
    return false;
  }
  return icon[y] & (1 << (ICON_SIZE - 1 - x));
}

// The icon sits in the middle of the cell, with a one pixel outline of the
// opposite color so that it stands out on light and dark squares
static void drawPiece(mcumax_piece piece, int left, int top) {
  const uint16_t *icon = ICONS[MCUMAX_PIECE_TYPE(piece) - MCUMAX_PAWN];
  bool black = MCUMAX_PIECE_COLOR(piece) == MCUMAX_BLACK;
  uint16_t body = black ? TFT_BLACK : TFT_WHITE;
  uint16_t outline = black ? TFT_WHITE : TFT_BLACK;

  for (int y = 0; y < CELL; y++) {
    for (int x = 0; x < CELL; x++) {
      if (isSet(icon, x - 1, y - 1)) {
        M5.Display.drawPixel(left + x, top + y, body);
        continue;
      }
      bool nextToBody = false;
      for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
          nextToBody |= isSet(icon, x - 1 + dx, y - 1 + dy);
        }
      }
      if (nextToBody) {
        M5.Display.drawPixel(left + x, top + y, outline);
      }
    }
  }
}

void draw_board() {
  bool flipped = selectedColor == MCUMAX_BLACK;
  uint16_t light = M5.Display.color565(222, 190, 140);
  uint16_t dark = M5.Display.color565(140, 95, 60);

  for (int row = 0; row < 8; row++) {
    for (int col = 0; col < 8; col++) {
      // mcu-max files and ranks go from 0 (a, 1) to 7 (h, 8)
      int file = flipped ? 7 - col : col;
      int rank = flipped ? row : 7 - row;
      int left = BOARD_LEFT + col * CELL;
      int top = BOARD_TOP + row * CELL;

      M5.Display.fillRect(left, top, CELL, CELL,
                          (row + col) % 2 == 0 ? light : dark);
      mcumax_piece piece = mcumax_get_piece(MCUMAX_SQUARE(file, rank));
      if (piece != MCUMAX_EMPTY) {
        drawPiece(piece, left, top);
      }
    }
  }

  M5.Display.setTextSize(1);
  for (int i = 0; i < 8; i++) {
    int file = flipped ? 7 - i : i;
    int rank = flipped ? i : 7 - i;
    M5.Display.drawString(String((char)('1' + rank)), BOARD_LEFT - 5,
                          BOARD_TOP + i * CELL + CELL / 2);
    M5.Display.drawString(String((char)('a' + file)),
                          BOARD_LEFT + i * CELL + CELL / 2,
                          BOARD_TOP + 8 * CELL + 6);
  }
}
