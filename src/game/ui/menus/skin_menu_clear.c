#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 skin_menu_short_view[];
#define D_321B98 (D_321B98_[0])

/* Zeroes the 0x13E4 bytes of state of the skin screen (probably the character skin shop). */
void skin_menu_clear(void) {
    fill_words(&skin_menu_short, 0, 0x13E4);
}
