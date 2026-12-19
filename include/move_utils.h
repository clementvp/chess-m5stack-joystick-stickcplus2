#pragma once
#include <Arduino.h>
#include <M5Unified.h>
#include <mcu-max.h>

void print_move(mcumax_move move);
// Must be called before the move is played
bool is_promotion(mcumax_move move);