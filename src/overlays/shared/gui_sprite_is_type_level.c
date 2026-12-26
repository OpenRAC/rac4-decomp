#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ui_widget_is_kind_of(s32 arg0, s32 arg1);
s32 D_00220488 = 0;
extern s32 gui_element_type_level;
// Return 1 when type_id equals D_00220488 or `gui_element_type_level`, else the helper result masked to a byte.
s32 gui_sprite_is_type_level(s32 object, s32 type_id) {
    s32 result;

    if (type_id != D_00220488) {
        if (gui_element_type_level == type_id) {
            result = 1;
        } else {
            result = ui_widget_is_kind_of(object, type_id);
        }
        return result & 0xFF;
    }
    return 1;
}
