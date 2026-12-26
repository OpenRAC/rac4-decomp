#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 leaderboard_menus_short_view[];
#define D_31E898 (D_31E898_[0])

/* Zeroes the 0x14A0 bytes of state of the four leaderboard screens (probably a money ranking). */
void leaderboard_menu_clear(void) {
    fill_words(&leaderboard_menus_short, 0, 0x14A0);
}
