#include "common.h"
#include "names/levels.h"

extern s32 mp_widget_state_set(void *object, s32 new_mode);

/* Changes the widget state; when an always-active list enters state 5 it selects the last (-2)
   or first (-1) entry according to the entry mode, and otherwise clears the active byte below
   state 5. */
s32 mp_list_box_state_set(u8 *list, s32 new_state, s32 entry_mode) {
    s32 r;

    r = mp_widget_state_set(list, new_state);
    if (list[0x10E79] == 1) {
        if (r != 5 && new_state == 5) {
            if (entry_mode == 1) {
                (*(void (**)(u8 *, s32))(*(u8 **)(list + 0x58) + 0xA4))(list, -2);
            } else if (entry_mode == 2 || *(s32 *)(list + 0x10A60) < 0) {
                (*(void (**)(u8 *, s32))(*(u8 **)(list + 0x58) + 0xA4))(list, -1);
            }
        }
    } else if (new_state < 5) {
        list[0x10E78] = 0;
    }
    return r;
}
