#include "common.h"
#include "names/game.h"

void func_004A4DA0(void);
s32 gui_context_select(s32 a0);
s32 gui_context_current(void);

s32 func_004A3A28(s32);
s32 func_005014B0(s32);
extern s32 D_307B30_[];
#define D_307B30 (D_307B30_[0])

/* Closes a player's popup screen, closing the shared one too when no player is left. */
void func_004A4E70(s32 player) {
    s32 temp_a0;
    s32 previous;

    temp_a0 = D_307B30 & ~(1 << player);
    D_307B30 = temp_a0;
    if (temp_a0 == 0) {
        func_004A4DA0();
    }
    previous = gui_context_current();
    gui_context_select(player);
    func_005014B0(func_004A3A28(player));
    gui_context_select(previous);
}
