#include "common.h"
#include "names/levels.h"

s32 turret_lesson_is_complete(u8 *a0);

/* Returns 1.0 when the moby is in state 0x13 or 0x14, otherwise 0.0. */
f32 turret_lesson_get_progress(u8 *moby) {
    if (!turret_lesson_is_complete(moby)) {
        return 0.0f;
    }
    return 1.0f;
}
