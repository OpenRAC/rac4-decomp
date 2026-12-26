#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_widget_is_kind_of(s32 arg0, s32 arg1);
s32 gui_frame_type = 0;
extern s32 gui_element_type;
/* Type check of the frame element: returns 1 for the frame or base element type id, else defers
   to the root object's check. */
s32 gui_frame_is_type(s32 element, s32 type_id) {
    s32 var_v0;

    if (type_id != gui_frame_type) {
        if (gui_element_type == type_id) {
            var_v0 = 1;
        } else {
            var_v0 = ui_widget_is_kind_of(element, type_id);
        }
        return var_v0 & 0xFF;
    }
    return 1;
}
