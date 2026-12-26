#include "common.h"
#include "names/core.h"

// Return the word at +0x26C.
s32 list_box_tag_get_default_color(s32 *arg0) {
    return arg0[0x26C / 4];
}
