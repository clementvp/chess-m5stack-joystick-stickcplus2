
#pragma once

#include "state.h"

void AiMove();
// Forgets the previous game
void ai_reset();
bool ai_has_last_move();
// True while AiMove() waits for the player to acknowledge its move
bool ai_move_on_screen();
void ai_draw_last_move();
