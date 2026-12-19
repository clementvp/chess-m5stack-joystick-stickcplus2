#include "move_utils.h"

const int MOVE_STRING_OFFSET = 60;

void print_move(mcumax_move move) {
  String fromStr = String((char)('a' + (move.from & 0x07))) +
                   String((char)('1' + 7 - ((move.from & 0x70) >> 4)));
  String toStr = String((char)('a' + (move.to & 0x07))) +
                 String((char)('1' + 7 - ((move.to & 0x70) >> 4)));
  M5.Display.drawString("Ai move:", M5.Display.width() / 2,
                        M5.Display.height() / 5);
  M5.Display.drawString("->", M5.Display.width() / 2, M5.Display.height() / 2);
  M5.Display.drawString(fromStr, M5.Display.width() / 2 - MOVE_STRING_OFFSET,
                        M5.Display.height() / 2);
  M5.Display.drawString(toStr, M5.Display.width() / 2 + MOVE_STRING_OFFSET,
                        M5.Display.height() / 2);
}

bool is_promotion(mcumax_move move) {
  int rank = MCUMAX_SQUARE_RANK(move.to);
  return MCUMAX_PIECE_TYPE(mcumax_get_piece(move.from)) == MCUMAX_PAWN &&
         (rank == 0 || rank == 7);
}
