#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 spawn_wave_count_class(void *, s32);
extern s32 timed_kill_objective_classes[];
extern u8 *moby_array_short;
extern u8 *moby_array_end_short;

// Count objects matching the given id (or all ids when -1), asking 0x2112 objects through `spawn_wave_count_class`.
s32 timed_kill_objective_count_mobys(s32 arg0) {
    u8 *p;
    s32 count = 0;
    s32 i;

    for (p = moby_array_short; p < moby_array_end_short; p += 0x100) {
        if ((arg0 == -1 || arg0 == timed_kill_objective_classes[16]) && *(s16 *)(p + 0xBC) == timed_kill_objective_classes[16]) {
            count++;
        } else if (*(s16 *)(p + 0xBC) == 0x2112) {
            if (arg0 == -1) {
                for (i = 0; i < 20; i++) {
                    count += spawn_wave_count_class(*(void **)(p + 0xAC), timed_kill_objective_classes[i]);
                }
            } else {
                count += spawn_wave_count_class(*(void **)(p + 0xAC), arg0);
            }
        }
    }
    return count;
}
