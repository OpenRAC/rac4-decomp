#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 star_map_menus_short_view[];
#define D_30B358 (D_30B358_[0])

/* Zeroes the first 0x258-byte menu record at `star_map_menus`. */
void destination_menu_clear_state(void) {
    fill_words(&star_map_menus_short, 0, 0x258);
}
