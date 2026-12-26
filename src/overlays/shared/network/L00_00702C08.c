#include "common.h"
#include "names/resident_data.h"

extern u8 *match_setup_short;
extern s32 current_level_short;

// True when the object at `match_setup_short` is in mode 2, or when `current_level_short` holds one of
// the four values at 0x2E..0x31.
s32 func_L00_00702C08(void) {
    s32 r = 0;
    u8 *p = match_setup_short;

    if ((p != 0 && p[0x1A9] == 2) || (u32)(current_level_short - 0x2E) < 4) {
        r = 1;
    }
    return r;
}
