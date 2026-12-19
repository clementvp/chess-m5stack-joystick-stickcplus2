#pragma once

enum State {
  INIT,
  CHOOSECOLOR,
  CHOOSEDIFFICULTY,
  INGAME,
  PLAYERMOVE,
  AIMOVE,
  GAMEOVER,
  MENU
};

enum PlayerMoveSelection { FROMROW, FROMCOL, TOROW, TOCOL };
