/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_0061F8C8(s32, s32);
s32 func_L00_00622AA8(s32);

/* Makes two fixed calls: one with 0, then one with 0 and 2. */
void ui_player_open_menu_page(void) {
    func_L00_00622AA8(0);
    func_L00_0061F8C8(0, 2);
}
