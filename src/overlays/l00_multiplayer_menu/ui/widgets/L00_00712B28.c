#include "common.h"

extern s32 func_L00_00710858();

/* Changes the widget state; when an always-active menu enters state 5 it selects the last (-2)
   or first (-1) item according to the entry mode, and otherwise clears the active byte below
   state 5. */
s32 func_L00_00712B28(void *menu, s32 new_state, s32 entry_mode) {
    u8 *p = (u8 *)menu;
    s32 result = func_L00_00710858();
    u8 mode = p[0x531];

    if (mode == 1) {
        if (result != 5) {
            if (new_state == 5) {
                if (entry_mode == mode) {
                    (*(void (**)(void *, s32))(*(u8 **)(p + 0x58) + 0xA4))(menu, -2);
                } else if (entry_mode == 2 || *(s32 *)(p + 0x524) < 0) {
                    (*(void (**)(void *, s32))(*(u8 **)(p + 0x58) + 0xA4))(menu, -1);
                }
            }
        }
    } else if (new_state < 5) {
        p[0x530] = 0;
    }
    return result;
}
