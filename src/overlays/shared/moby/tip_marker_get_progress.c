#include "common.h"
#include "names/levels.h"

s32 tip_marker_is_done(u8 *a0);

/* Returns 1.0 if the moby is in state 3 and 0.0 otherwise. */
f32 tip_marker_get_progress(u8 *moby) {
    if (!tip_marker_is_done(moby)) {
        return 0.0f;
    }
    return 1.0f;
}
