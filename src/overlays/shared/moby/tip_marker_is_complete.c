#include "common.h"
#include "names/levels.h"

/* Returns whether the moby's state is 2 or higher. */
s32 tip_marker_is_complete(u8 *moby) {
    return moby[0x20] >= 2;
}
