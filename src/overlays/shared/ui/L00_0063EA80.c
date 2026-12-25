#include "common.h"
#include "names/game.h"

/* Sets the flag byte D_0021F0B8 and runs the menu helpers; arg0 nonzero takes the other branch. */
extern void func_00497980(s32 arg0);
extern void func_0049B208(s32);
extern void func_0049B2F8(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);

s8 D_0021F0B8 = 0;

/* With a nonzero argument sends the current context's menu to page 5. Otherwise probably plays
   menu sound 8, goes back one menu page and sets D_0021F0B8. */
void func_L00_0063EA80(s32 to_page_5) {
    if (to_page_5 != 0) {
        func_0049B2F8(gui_context_current(), 5);
        return;
    }
    func_00497980(8);
    func_0049B208(gui_context_current());
    D_0021F0B8 = 1;
}
