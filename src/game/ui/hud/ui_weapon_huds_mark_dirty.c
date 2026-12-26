/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 quick_select_request_split_redraw();
s32 dpad_hud_request_redraw();

/* Calls `quick_select_request_split_redraw` and then `dpad_hud_request_redraw`. */
void ui_weapon_huds_mark_dirty(void) {
    quick_select_request_split_redraw();
    dpad_hud_request_redraw();
}
