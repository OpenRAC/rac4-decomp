/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497908(s32, s32);
s32 func_0049A6B0(s32, s32);
s32 func_004AD1B8();
s32 gui_context_current();

/* Releases the map widgets, frees lock 0x18 and clears the player's HUD bit 0x10. */
void func_004AA068(s32 screen) {
    s32 player;

    player = gui_context_current();
    func_004AD1B8();
    func_00497908(player, 0x18);
    func_0049A6B0(player, 0x10);
}
