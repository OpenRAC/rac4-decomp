#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 weapon_mod_menus_short_view[];
#define D_30B7F8 (D_30B7F8_[0])

/* Zeroes the first 0x74-byte weapon mod menu record at `weapon_mod_menus`. */
void weapon_mod_menu_clear_state(void) {
    fill_words(&weapon_mod_menus_short, 0, 0x74);
}
