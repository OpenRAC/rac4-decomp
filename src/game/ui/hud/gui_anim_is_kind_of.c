#include "common.h"
#include "names/game.h"

extern s32 ui_widget_is_kind_of(s32 arg0, s32 arg1);

// Returns 1 for a1 == 0x10, otherwise tail-calls `ui_widget_is_kind_of` with the same arguments.
s32 gui_anim_is_kind_of(s32 arg0, s32 arg1) {
    if (arg1 == 0x10) {
        return 1;
    }
    return ui_widget_is_kind_of(arg0, arg1);
}
