/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049B2F8(s32, s32);
s32 gui_context_current();

/* Leaves the menus of the current player. */
void func_004D9BC8(void) {
    func_0049B2F8(gui_context_current(), -1);
}
