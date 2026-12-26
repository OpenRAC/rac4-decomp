#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

// Return 1 unless arg0 is 4; then return whether the +0xC word of the current 0x1C-byte entry is nonzero.
s32 difficulty_menu_row_is_allowed(s32 arg0) {
    u8 *entry;

    if (arg0 == 4) {
        entry = difficulty_menu_screens_short + gui_context_current() * 0x1C;
        return *(s32 *)(entry + 0xC) != 0;
    }
    return 1;
}
