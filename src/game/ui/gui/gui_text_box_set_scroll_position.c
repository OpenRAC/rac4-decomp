#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_text_widget_set_scroll(void *, s32, f32, f32);
extern s32 gui_text_box_type;

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), run `ui_text_widget_set_scroll` with 1 and the two values and return 1; otherwise
// return 0.
s32 gui_text_box_set_scroll_position(void *handle, f32 value, f32 value2) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_text_box_type) != 0) {
        ui_text_widget_set_scroll(handle, 1, value, value2);
        return 1;
    }
    return 0;
}
