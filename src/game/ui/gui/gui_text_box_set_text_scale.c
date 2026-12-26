#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_text_box_type;
s32 ui_text_widget_set_text_scale(void *, f32);

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), run `ui_text_widget_set_text_scale` with the value and return 1; otherwise return 0.
s32 gui_text_box_set_text_scale(void *handle, f32 value) {
    u8 *object = handle;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (method(handle, gui_text_box_type) == 0) goto fail;
    ui_text_widget_set_text_scale(handle, value);
    return 1;
fail:
    return 0;
}
