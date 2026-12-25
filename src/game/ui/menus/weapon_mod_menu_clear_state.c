#include "common.h"
#include "names/game.h"

s32 fill_words(void *, s32, s32);
extern s32 D_30B7F8_[];
#define D_30B7F8 (D_30B7F8_[0])

/* Zeroes the first 0x74-byte weapon mod menu record at D_0030B7F8. */
void weapon_mod_menu_clear_state(void) {
    fill_words(&D_30B7F8, 0, 0x74);
}
