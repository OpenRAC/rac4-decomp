#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_widget_is_kind_of(s32 arg0, s32 arg1);
extern s32 gui_element_type;
s32 gui_image_type = 0;

/* Returns 1 when type_id is the image widget's type, its base widget type or another type the
   root check accepts. */
s32 ui_image_widget_is_kind_of(s32 widget, s32 type_id) {
    s32 result;

    if (type_id != gui_image_type) {
        if (gui_element_type == type_id) {
            result = 1;
        } else {
            result = ui_widget_is_kind_of(widget, type_id);
        }
        return result & 0xFF;
    }
    return 1;
}
