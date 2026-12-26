#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_text_widget_set_partial_text(void *, s32, s16, s16, s32);
extern s32 gui_text_box_type;

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), run `ui_text_widget_set_partial_text` with the four parameters and return 1; otherwise
// return 0.
s32 gui_text_box_set_partial_text(void *handle, s32 param_a, s16 param_b, s16 param_c, s32 param_d) {
    s32 (*method)(void *, s32);
    method = *(s32 (**)(void *, s32))((u8 *)*(void **)((u8 *)handle + 8) + 0x14);
    if (method(handle, gui_text_box_type) != 0) {
        ui_text_widget_set_partial_text(handle, param_a, param_b, param_c, param_d);
        return 1;
    }
    return 0;
}
