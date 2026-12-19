#include "sound.h"
#include "constants.h"
#include <M5Unified.h>

void beep() {
  // A tone at volume 0 still clicks on the Plus2 buzzer: do not play it at all
  if (M5.Speaker.getVolume() > 0) {
    M5.Speaker.tone(TONE_FREQ, TONE_DURATION);
  }
}
