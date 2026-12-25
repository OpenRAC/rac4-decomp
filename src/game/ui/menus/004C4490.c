/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049B208(s32);
s32 gui_context_current();

/* Calls func_0049B208 for the current context, which probably closes the menu screen. */
void func_004C4490(void) {
    func_0049B208(gui_context_current());
}
