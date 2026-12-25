/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004A66E0(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens a player's quick select screen. */
void func_004A6858(s32 player) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004A66E0(player));
    func_00505C90(func_004A66E0(player));
    gui_context_select(previous);
}
