#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8 table), call `ui_text_widget_set_line_height` with the object and the float and return 1; otherwise return 0. */
extern void ui_text_widget_set_line_height(void *arg0, f32 fparg0);
extern s32 gui_text_box_type;

/* If the element is a text box, sets its line height (a fraction of the screen) and marks it for
   redraw; returns 1, otherwise 0. */
s32 gui_text_box_set_line_height(void *element, f32 line_height) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_text_box_type) != 0) {
        ui_text_widget_set_line_height(element, line_height);
        return 1;
    }
    return 0;
}
