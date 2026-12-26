#include "common.h"
#include "names/game.h"

/* Sets flag 0x10000 in the sprite widget's flags and returns 0. */
s32 ui_sprite_widget_set_skip_layout(s32 *widget) {
    widget[3] = widget[3] | 0x10000;
    return 0;
}
