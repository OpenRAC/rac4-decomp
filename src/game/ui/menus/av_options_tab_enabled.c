#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 av_options_tabs_view[];
#define D_003D9528 (D_003D9528_[0])

/* Returns the enabled byte of the tab with the given index on the second options page. */
u8 av_options_tab_enabled(s32 tab) {
    return *((tab * 0x14) + (u8 *)&av_options_tabs);
}
