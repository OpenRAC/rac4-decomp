#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 options_menu_tabs_view[];
#define D_003D9370 (D_003D9370_[0])

/* Returns the enabled byte of the options tab with the given index (0x14-byte entries). */
u8 options_menu_tab_enabled(s32 tab) {
    return *((tab * 0x14) + (u8 *)&options_menu_tabs);
}
