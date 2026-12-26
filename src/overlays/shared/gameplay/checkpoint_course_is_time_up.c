#include "common.h"
#include "names/levels.h"
/* Returns true when the course timer has reached zero. */
s32 checkpoint_course_is_time_up(void *moby) {
    return (*(s16 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x84)) == 0;
}
