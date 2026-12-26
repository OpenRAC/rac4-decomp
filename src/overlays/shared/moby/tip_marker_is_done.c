#include "common.h"
#include "names/levels.h"

/* Returns whether the moby is in state 3. */
s32 tip_marker_is_done(u8 *moby) {
    return moby[0x20] == 3;
}
