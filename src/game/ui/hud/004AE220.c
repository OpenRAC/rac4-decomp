/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004AE040(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the d-pad panel for a player: selects that player's gui context, hands the panel's
   descriptor to the page and queues it, then restores the context. */
void func_004AE220(s32 player) {
    s32 previous_context;

    previous_context = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004AE040(player));
    func_00505C90(func_004AE040(player));
    gui_context_select(previous_context);
}
