#include "common.h"
#include "names/levels.h"

extern s32 mp_menu_play_sound(s32 identifier);

// Resets the part's counter and sets its slot from the list position and bounds.
void mp_ladder_screen_update_selection(u8 *a0) {
    s32 var;
    s32 pos;
    s32 base;

    *(s32 *)(a0 + 0x264) = 0;
    mp_menu_play_sound(0xAF);
    pos = *(s32 *)(a0 + 0x274);
    if (pos < *(s32 *)(a0 + 0x268)) {
        base = *(s32 *)(a0 + 0x260) - 0xC;
        var = pos - base;
    } else {
        var = 0xC;
    }
    *(s32 *)(a0 + 0x230) = var;
}
