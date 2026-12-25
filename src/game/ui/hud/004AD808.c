/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004AD690(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens a player's counter HUD screen; the counter is probably bolts. */
void func_004AD808(s32 player) {
    s32 previous;

    previous = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004AD690(player));
    func_00505C90(func_004AD690(player));
    gui_context_select(previous);
}
