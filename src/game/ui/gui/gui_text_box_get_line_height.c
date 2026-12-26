#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_text_widget_get_line_height(void *, s32);
extern s32 gui_text_box_type;

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8 table), call `ui_text_widget_get_line_height` with the object and arg1 and return 1; otherwise return 0.
s32 gui_text_box_get_line_height(void *arg0, s32 arg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(object, gui_text_box_type) != 0) {
        ui_text_widget_get_line_height(object, arg1);
        return 1;
    }
    return 0;
}
