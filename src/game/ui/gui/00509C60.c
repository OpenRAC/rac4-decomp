#include "common.h"
#include "names/game_data.h"

extern s32 gui_text_box_type;
s32 func_0050EE28(void *, f32);

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), run func_0050EE28 with the value and return 1; otherwise return 0.
s32 func_00509C60(void *handle, f32 value) {
    u8 *object = handle;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (method(handle, gui_text_box_type) == 0) goto fail;
    func_0050EE28(handle, value);
    return 1;
fail:
    return 0;
}
