#include "common.h"
#include "names/game.h"

extern void func_004B8B88(void);
extern s32 gui_context_current(void);
extern s32 func_005014B0(s32 a0);
/* Declared without a size so it is addressed with lui, not $gp (-G8). */
extern s32 D_0030A160_[];

/* Per-frame update of the options page: state 1 becomes 0, state 2 calls func_005014B0 to close,
   state 0 handles input. */
void func_004B80D0(s32 screen) {
    s32 *state;
    s32 phase;

    state = &D_0030A160_[gui_context_current() * 4];
    phase = *state;
    switch (phase) {
    case 1:
        *state = 0;
        return;
    case 2:
        func_005014B0(screen);
        break;
    case 0:
        func_004B8B88();
        break;
    }
}
