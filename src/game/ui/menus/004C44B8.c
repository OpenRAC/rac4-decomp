/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00498CF8();
s32 func_0049B2F8(s32, s32);
s32 gui_context_current();

/* Calls func_00498CF8, then func_0049B2F8 for the current context with -1; probably leaves the
   menus altogether. */
void func_004C44B8(void) {
    func_00498CF8();
    func_0049B2F8(gui_context_current(), -1);
}
