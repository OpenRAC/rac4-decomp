/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004D14F0(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Selects the given player's GUI context, passes the screen from func_004D14F0 to func_00501498
   and func_00505C90, restores the previous context and calls func_00497980. */
void func_004D1668(s32 arg0) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    func_00501498(func_004D14F0(arg0));
    func_00505C90(func_004D14F0(arg0));
    gui_context_select(temp_s1);
    func_00497980(0xB);
}
