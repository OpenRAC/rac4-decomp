/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004B8FF0(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Under the given player's context, registers the controls page, clears its handle and activates
   it, then plays menu sound 11. */
void func_004B91A0(s32 player) {
    s32 saved_player;

    saved_player = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004B8FF0(player));
    func_00505C90(func_004B8FF0(player));
    gui_context_select(saved_player);
    func_00497980(0xB);
}
