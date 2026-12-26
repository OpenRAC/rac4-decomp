/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 quick_select_request_split_redraw();
s32 func_004AF168();

/* Calls `quick_select_request_split_redraw` and then func_004AF168. */
void ui_weapon_huds_mark_dirty(void) {
    quick_select_request_split_redraw();
    func_004AF168();
}
