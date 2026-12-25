#include "common.h"
#include "names/game.h"

s32 func_004B0F08();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_309650_[];
#define D_309650 (D_309650_[0])

/* Adds a player to the ranked scoreboard's viewer mask, opening the overlay when the mask was
   empty. */
void func_004B0FA8(s32 player) {
    s32 previous_context;

    if (D_309650 == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        func_00501498(func_004B0F08());
        func_00505C90(func_004B0F08());
        gui_context_select(previous_context);
    }
    D_309650 |= 1 << player;
}
