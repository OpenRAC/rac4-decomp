/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049A6B0(s32, s32);
s32 func_004A9C00();
s32 gui_context_current();

/* Releases the quick select widgets and clears the player's HUD bit 1. */
void func_004A6AA8(void) {
    func_004A9C00();
    func_0049A6B0(gui_context_current(), 1);
}
