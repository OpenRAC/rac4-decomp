#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_lists_short[];

/* Returns the word at offset 0x2C of the 512-byte record arg0 in `ui_lists_short`. */
s32 ui_list_get_selection(s32 arg0) {
    s32 *p = (s32 *)(ui_lists_short + (arg0 << 9));
    return p[11];
}
