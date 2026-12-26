#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u32 card_screen_mode;

// Clear `card_screen_mode`.
void card_screen_close(void) {
    card_screen_mode = 0;
}
