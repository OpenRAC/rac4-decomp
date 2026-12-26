#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_image_type;

/* If the object's +8 table method at +0x14 accepts `gui_image_type`, store arg1 at +0x34 and return 1; otherwise return 0. */
s32 gui_image_set_shadow_color(void *arg0, s32 arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_image_type) != 0) {
        *(s32 *)(object + 0x34) = arg1;
        return 1;
    }
    return 0;
}
