#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_text_type;
/* Calls the method at +0x14 of arg0's table (+8) with `gui_text_type`; on a nonzero result stores arg1 at +0x4C and returns 1, else returns 0. */
s32 gui_text_set_text(void *arg0, s32 arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_text_type) != 0) {
        *(s32 *)(object + 0x4C) = arg1;
        return 1;
    }
    return 0;
}
