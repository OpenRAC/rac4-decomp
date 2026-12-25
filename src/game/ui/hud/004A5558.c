/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049A6B0(s32, s32);
s32 func_004A66B0();
s32 gui_context_current();

/* Releases the health HUD widgets and clears the player's HUD bit 2. */
void func_004A5558(s32 screen) {
    func_004A66B0();
    func_0049A6B0(gui_context_current(), 2);
}
