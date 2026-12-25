/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_0049B2F8(s32, s32);
s32 gui_context_current();

/* Return entry of the main page: with a nonzero argument it only passes 5 to func_0049B2F8,
   otherwise it plays UI sound 5 and passes -1. */
void func_004B6B50(void *highlight_only) {
    if (highlight_only != NULL) {
        func_0049B2F8(gui_context_current(), 5);
        return;
    }
    func_00497980(5);
    func_0049B2F8(gui_context_current(), -1);
}
