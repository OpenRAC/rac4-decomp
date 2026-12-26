#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_006A73B0(void *, s32, f32, f32);
extern s32 gui_text_box_type_level;

// If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8
// table), run func_006A73B0 with 1 and the two values and return 1; otherwise
// return 0.
s32 gui_text_box_set_scroll_position_level(void *handle, f32 value, f32 value2) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_text_box_type_level) != 0) {
        func_006A73B0(handle, 1, value, value2);
        return 1;
    }
    return 0;
}
