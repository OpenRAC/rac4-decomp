#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern u8 hill_hold_timers[];

/* Return the signed word at the start of the indexed 16-byte entry. */
s64 hill_hold_timer_get_remaining(s32 index)
{
    return *((s32 *)&hill_hold_timers + 4 * index);
}
