#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

s32 func_00540040();
s32 func_005400C0();
void command_menu_set_open();
s32 command_menu_entry_is_empty();
s32 command_menu_entry_is_enabled();
void command_menu_press_button();
s32 command_menu_button_masks[2] = {0};

// Returns the first of four slots that is free, usable and masked in, after activating it; -1 otherwise.
s32 command_menu_poll_buttons(u8 *arg0) {
    s32 *p;
    s32 i;
    u8 *obj;

    if (arg0[0x266D] != 0 && (func_00540040(arg0[0x2FEA]) & 0x10)) {
        return -1;
    }
    if (func_005400C0(arg0[0x2FEA]) != 2) {
        p = command_menu_button_masks;
        for (i = 0; i < 4; i++, p++) {
            if (command_menu_entry_is_empty(arg0[0x2FEA], i) == 0 && command_menu_entry_is_enabled(arg0[0x2FEA], i) != 0) {
                obj = *(u8 **)(arg0 + 0x2F00);
                if (~*(s32 *)(obj + 0x1BC) & *(s32 *)(obj + 0x1B0) & *p) {
                    command_menu_press_button(arg0[0x2FEA], i);
                    command_menu_set_open(arg0[0x2FEA], 0);
                    return i;
                }
            }
        }
    }
    return -1;
}
