#include "common.h"
#include "names/levels.h"
extern f32 progress_group_get_progress(void *);
/* Returns whether the group's progress has reached 1. */
s32 progress_group_is_complete(void *moby) {
    return progress_group_get_progress(moby) >= 1.0f;
}
