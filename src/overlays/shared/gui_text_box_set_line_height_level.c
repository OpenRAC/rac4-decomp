#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_text_box_type_level;
s32 func_006A7360(void *, f32);

// If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8
// table), run func_006A7360 with the value and return 1; otherwise return 0.
s32 gui_text_box_set_line_height_level(void *handle, f32 value) {
    u8 *object = handle;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (method(handle, gui_text_box_type_level) == 0) goto fail;
    func_006A7360(handle, value);
    return 1;
fail:
    return 0;
}
