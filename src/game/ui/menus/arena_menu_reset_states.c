#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 arena_menus_short_view[];
#define D_30A6F0 (D_30A6F0_[0])

/* Clears the 0x534-byte menu record at `arena_menus_short`. */
void arena_menu_reset_states(void) {
    fill_words(&arena_menus_short, 0, 0x534);
}
