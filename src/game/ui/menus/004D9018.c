/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 func_0049B2F8(s32, s32);
s32 gui_context_current();

/* Sets a byte flag through func_00498CF8 and leaves the menus of the current player. */
void func_004D9018(void) {
    func_00498CF8();
    func_0049B2F8(gui_context_current(), -1);
}
