#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_text_box_type_level;

// If the object's method at +0x14 of its +8 table accepts `gui_text_box_type_level`, store arg1 at +0x34 and return 1; otherwise return 0.
s32 gui_text_box_set_shadow_color_level(void *arg0, s32 arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_text_box_type_level) != 0) {
        *(s32 *)(object + 0x34) = arg1;
        return 1;
    }
    return 0;
}
