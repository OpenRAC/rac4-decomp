#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 cheat_menu_screens_short_view[];
#define D_31A960 (D_31A960_[0])

/* Zeroes the 0x690 bytes of state of the four cheat menu screens. */
void cheat_menu_clear(void) {
    fill_words(&cheat_menu_screens_short, 0, 0x690);
}
