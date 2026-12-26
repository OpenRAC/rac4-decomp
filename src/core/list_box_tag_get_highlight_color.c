#include "common.h"
#include "names/core.h"

// Return the word at +0x268.
s32 list_box_tag_get_highlight_color(s32 *arg0) {
    return arg0[0x268 / 4];
}
