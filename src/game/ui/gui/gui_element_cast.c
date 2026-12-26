#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_type;

/* Calls the handler at +0x14 of arg0's +8 object with the global; returns arg0 if it reports nonzero, else NULL. */
void *gui_element_cast(void *arg0) {
    s32 (*fn)(void *, s32);
    s32 r;

    if (arg0 != NULL) {
        fn = *(s32 (**)(void *, s32))(*(u8 **)((u8 *)arg0 + 8) + 0x14);
        r = fn(arg0, gui_element_type);
        if (r != 0) {
            return arg0;
        }
    }
    return NULL;
}
