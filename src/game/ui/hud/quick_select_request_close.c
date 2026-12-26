#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 quick_select_short[];

/* Sets a player's quick select state word to 1. */
void quick_select_request_close(s32 player) {
    *((s32 *)(quick_select_short + (player * 0xB8))) = 1;
}
