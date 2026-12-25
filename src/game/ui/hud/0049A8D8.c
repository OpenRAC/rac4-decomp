/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004B54D8();
s32 gui_context_select(s32);
s32 gui_context_current();

/* Switches to GUI context 0 and back, then calls func_004B54D8. */
void func_0049A8D8(void) {
    s32 saved_context;

    saved_context = gui_context_current();
    gui_context_select(0);
    gui_context_select(saved_context);
    func_004B54D8();
}
