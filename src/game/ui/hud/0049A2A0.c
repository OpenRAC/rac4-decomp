/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00499DF8(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Switches to a GUI context, resets and opens its screen from func_00499DF8, then restores the
   previous context. */
void func_0049A2A0(s32 context) {
    s32 saved_context;

    saved_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_00499DF8(context));
    func_00505C90(func_00499DF8(context));
    gui_context_select(saved_context);
}
