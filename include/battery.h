#pragma once

// Clears the screen and redraws the battery indicator
void screen_clear();
// Refreshes the indicator from time to time; call from loop()
void battery_update();
