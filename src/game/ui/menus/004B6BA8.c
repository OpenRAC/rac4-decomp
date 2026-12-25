#include "common.h"
#include "names/game.h"

/* Sets the flag byte D_0021F7E8 and runs the menu helpers; arg0 nonzero takes the other branch. */
extern void func_00497980(s32 arg0);
extern void func_0049B208(s32);
extern void func_0049B2F8(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);

s8 D_0021F7E8 = 0;

/* Return entry of the second page: with a nonzero argument it only passes 5 to func_0049B2F8,
   otherwise it goes back a menu level with a sound and keeps the open sound enabled. */
void func_004B6BA8(s32 highlight_only) {
    if (highlight_only != 0) {
        func_0049B2F8(gui_context_current(), 5);
        return;
    }
    func_00497980(8);
    func_0049B208(gui_context_current());
    D_0021F7E8 = 1;
}
