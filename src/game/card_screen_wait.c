#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void card_screen_close(void);

s32 card_screen_step = 0;

// Advances a three-state counter, calling `card_screen_close` in the last state.
void card_screen_wait(void) {
    switch (card_screen_step) {
    case 0:
        card_screen_step = 1;
        return;
    case 1:
        card_screen_step = 2;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
