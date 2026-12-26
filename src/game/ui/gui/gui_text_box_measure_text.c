#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_text_box_type;
extern void ui_text_widget_get_text_size(void *, s32, s32);

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), pass the object and the two arguments on to `ui_text_widget_get_text_size` and return 1;
// otherwise return 0.
s32 gui_text_box_measure_text(void *handle, s32 arg_a, s32 arg_b) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_text_box_type) != 0) {
        ui_text_widget_get_text_size(handle, arg_a, arg_b);
        return 1;
    }
    return 0;
}
