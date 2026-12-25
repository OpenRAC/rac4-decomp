#include "common.h"
#include "names/game.h"

s32 func_004AFE50();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_3095B0_[];
#define D_3095B0 (D_3095B0_[0])

/* Adds a player to the team scoreboard's viewer mask, opening the overlay when the mask was
   empty. */
void func_004AFF38(s32 player) {
    s32 previous_context;

    if (D_3095B0 == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        func_00501498(func_004AFE50());
        func_00505C90(func_004AFE50());
        gui_context_select(previous_context);
    }
    D_3095B0 |= 1 << player;
}
