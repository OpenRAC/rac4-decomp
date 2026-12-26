#include "common.h"
#include "names/levels.h"

// Returns one of two constants depending on whether the byte at arg0 is nonzero.
s32 picture_list_get_entry_color_level(u8 *arg0) {
    s32 r = 0x80404040;

    if (*arg0 == 0) {
        r = 0x80808080;
    }
    return r;
}
