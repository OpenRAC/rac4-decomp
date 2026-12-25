#include "common.h"
#include "names/game.h"

s32 func_004A9E50(s32);
s32 func_004AD2B8();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_308B60_[];
#define D_308B60 (D_308B60_[0])

/* Opens a player's map screen, opening the shared one first if no player had it. */
void func_004AD358(s32 player) {
    s32 previous;

    if (D_308B60 == 0) {
        func_004AD2B8();
    }
    D_308B60 |= 1 << player;
    previous = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004A9E50(player));
    func_00505C90(func_004A9E50(player));
    gui_context_select(previous);
}
