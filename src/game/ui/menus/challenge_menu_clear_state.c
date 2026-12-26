#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 challenge_menus_short_view[];
#define D_30B9D8 (D_30B9D8_[0])

/* Zeroes the 0x1660 bytes of challenge menu records at `challenge_menus`. */
void challenge_menu_clear_state(void) {
    fill_words(&challenge_menus_short, 0, 0x1660);
}
