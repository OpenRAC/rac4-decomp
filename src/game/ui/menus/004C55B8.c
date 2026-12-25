/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004C14F0(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the weapon mod screen for context `context`, restores the previous context and plays sound 5. */
void func_004C55B8(s32 context) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_004C14F0(context));
    func_00505C90(func_004C14F0(context));
    gui_context_select(previous_context);
    func_00497980(5);
}
