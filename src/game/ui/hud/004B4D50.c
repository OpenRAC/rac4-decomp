#include "common.h"
#include "names/game.h"

s32 func_004B4C90();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_309840_[];
#define D_309840 (D_309840_[0])

/* Adds a player to the meter overlay's viewer mask, opening the overlay when the mask was empty. */
void func_004B4D50(s32 player) {
    s32 previous_context;

    if (D_309840 == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        func_00501498(func_004B4C90());
        func_00505C90(func_004B4C90());
        gui_context_select(previous_context);
    }
    D_309840 |= 1 << player;
}
