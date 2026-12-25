#include "common.h"
#include "names/game.h"

s32 func_004A3A28(s32);
s32 func_004A4D48();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_307B30_[];
#define D_307B30 (D_307B30_[0])

/* Opens a player's popup screen, opening the shared one first if no player had it. */
void func_004A4DE8(s32 player) {
    s32 previous;

    if (D_307B30 == 0) {
        func_004A4D48();
    }
    D_307B30 |= 1 << player;
    previous = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004A3A28(player));
    func_00505C90(func_004A3A28(player));
    gui_context_select(previous);
}
