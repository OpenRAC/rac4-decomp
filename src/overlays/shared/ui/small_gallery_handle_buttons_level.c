/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0061FCC8(s32 a0);
void func_00622B10(s32 a0);
void small_gallery_close_all_level(void);
void func_00661D48(s32 a0);
s32 func_0069DC90(void);

/* Handles menu buttons, probably for the 7-entry picture gallery screen: code 2 goes back, codes
   7 and 8 call func_00661D48 with 1 or 0 and code 13 closes the menu. */
void small_gallery_handle_buttons_level(void) {
    s32 context;
    s32 button;
    s32 move_arg;

    move_arg = 0;
    context = func_0069DC90();
    button = func_0061FCC8(6);
    switch (button) {
    case 2:
        func_00622B10(context);
        return;
    case 7:
        move_arg = 1;
        /* fallthrough */
    case 8:
        func_00661D48(move_arg);
        break;
    case 13:
        small_gallery_close_all_level();
        break;
    }
}
