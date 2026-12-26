#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_widget_is_kind_of(void);
extern s32 gui_element_type;

// Return 1 if arg matches 8 or the current value; otherwise call the handler.
s32 gui_group_is_type(void *unused, s32 arg1) {
    s32 var_v0;

    if (arg1 == 8) {
        return 1;
    }
    if (gui_element_type == arg1) {
        var_v0 = 1;
    } else {
        var_v0 = ui_widget_is_kind_of();
    }
    return var_v0 & 0xFF;
}
