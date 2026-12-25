/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_0049B208(s32);
s32 func_0049B2F8(s32, s32);
s32 gui_context_current();

/* Return entry of the fourth page: with a nonzero argument it only passes 5 to func_0049B2F8,
   otherwise it goes back a menu level with a sound. */
void func_004B6C58(void *highlight_only) {
    if (highlight_only != NULL) {
        func_0049B2F8(gui_context_current(), 5);
        return;
    }
    func_00497980(8);
    func_0049B208(gui_context_current());
}
