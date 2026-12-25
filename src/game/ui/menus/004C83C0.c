/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004C82C8();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the screen from func_004C82C8 in context 0 and restores the previous context. */
void func_004C83C0(void) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(0);
    func_00501498(func_004C82C8());
    func_00505C90(func_004C82C8());
    gui_context_select(previous_context);
}
