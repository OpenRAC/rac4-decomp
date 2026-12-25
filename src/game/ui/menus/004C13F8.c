#include "common.h"
#include "names/game.h"
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 func_004BD468(s32);
extern void func_00501498(s32);
extern void func_00505C90(s32);
extern void func_00497980(s32);
extern s32 D_30B358[];
u8 D_0021F939 = 0;
u8 D_0021F93A_pad = 0;
u8 D_0021F93B = 0;
/* Opens the menu for context `context`: activates its screen, plays sound 5 unless one of two flag
   bytes is set, and sets bit 1 of the menu record's flags. */
void func_004C13F8(s32 context) {
    s32 *menu;
    s32 previous_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_004BD468(context));
    func_00505C90(func_004BD468(context));
    gui_context_select(previous_context);
    if (D_0021F939 == 0) {
        if (D_0021F93B == 0) func_00497980(5);
    }
    menu = (s32 *)((context * 0x258) + (s32)&D_30B358[0]);
    menu[1] |= 2;
}
