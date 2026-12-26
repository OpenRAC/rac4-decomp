#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_text_widget_get_end_position(void *arg0, f32 *arg1, f32 *arg2);
extern s32 gui_text_box_type;

/* If the element is a text box, writes the recorded width and height of its drawn text to the
   two outputs and returns 1; otherwise returns 0. */
s32 gui_text_box_get_end_position(void *element, s32 out_width, s32 out_height) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(object, gui_text_box_type) != 0) {
        ui_text_widget_get_end_position(object, (f32 *)out_width, (f32 *)out_height);
        return 1;
    }
    return 0;
}
