/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"

s32 func_004983E8(s32 arg0);
s32 func_0049B208(s32 arg0);
void func_004D1DA0(s32 arg0);
void func_L00_00659D48(void);
s32 gui_context_current(void);

/* Handles the picture list screen's buttons: code 2 goes back a page, codes 5 and 6 move the
   selection one way or the other and code 13 closes the menu. */
void func_L00_00659CB8(void) {
    s32 move_arg;
    s32 context;
    s32 button;

    move_arg = 0;
    context = gui_context_current();
    button = func_004983E8(6);
    switch (button) {
    case 2:
        func_0049B208(context);
        break;
    case 5:
        move_arg = 1;
    case 6:
        func_004D1DA0(move_arg);
        break;
    case 13:
        func_L00_00659D48();
        break;
    case 1: case 3: case 4: case 7: case 8: case 9: case 10: case 11: case 12: default:
        return;
    }
}
