/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_0049A6B0(s32, s32);
s32 func_004AE018();
s32 gui_context_current();

/* Releases the counter HUD widgets and clears the player's HUD bit 4. */
void func_004AD8E8(void) {
    func_004AE018();
    func_0049A6B0(gui_context_current(), 4);
}
