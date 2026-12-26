/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 ui_widget_is_kind_of();
extern s32 gui_element_type_view[];
#define D_00220B50 (D_00220B50_[0])

/* Returns 1 when the type id is 2, the base widget type or one the root check accepts. */
s32 ui_label_widget_is_kind_of(s32 widget, u32 type_id) {
    s32 result;

    if (type_id != 2) {
        if (gui_element_type == type_id) {
            result = 1;
        } else {
            result = ui_widget_is_kind_of();
        }
        return result & 0xFF;
    }
    return 1;
}
