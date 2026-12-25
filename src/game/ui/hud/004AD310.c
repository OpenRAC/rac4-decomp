/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004A9C30();
s32 func_005014B0(s32);
s32 gui_context_select(s32);
s32 gui_context_current();

/* Closes the shared map screen in UI context 4. */
void func_004AD310(void) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(4);
    func_005014B0(func_004A9C30());
    gui_context_select(previous);
}
