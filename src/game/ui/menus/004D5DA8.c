/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004D5C30(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the results screen under the given player's menu context and plays a sound. */
void func_004D5DA8(s32 player) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004D5C30(player));
    func_00505C90(func_004D5C30(player));
    gui_context_select(temp_s1);
    func_00497980(0xB);
}
