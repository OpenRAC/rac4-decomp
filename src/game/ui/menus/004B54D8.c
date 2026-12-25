#include "common.h"
#include "names/game.h"

s32 func_004B5478();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern u8 D_00221770;

/* Increments the reference count of the mission banner overlay, opening it on the first use. */
void func_004B54D8(void) {
    s32 previous_context;

    if (D_00221770 == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        func_00501498(func_004B5478());
        func_00505C90(func_004B5478());
        gui_context_select(previous_context);
    }
    D_00221770 += 1;
}
