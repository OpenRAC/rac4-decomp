#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 save_menu_mode = 0;
extern s32 save_slot_is_used(s32);

// Returns 1 when the flag `save_menu_mode` is set, otherwise the result of `save_slot_is_used`.
s32 save_slot_is_selectable(s32 arg0) {
    s32 ret;

    if (save_menu_mode != 0) {
        ret = 1;
    } else {
        ret = save_slot_is_used(arg0);
    }
    return ret;
}
