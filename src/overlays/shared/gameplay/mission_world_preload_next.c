/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_00653498(void);
extern void *func_006C1008(s32);
extern s32 func_L00_00702608(s32, s32);
extern s32 *mission_get_record(s32);
extern s32 mission_world_preload(s32 arg0);
extern s32 str_low[];
s32 current_mission = 0;

// If the entry for the current index matches, queues the next entry's value when its object has no pending flag.
void mission_world_preload_next(void) {
    s32 *a;
    s32 next;
    s32 *b;

    a = mission_get_record(current_mission);
    if (*a == func_00653498()) {
        next = current_mission + 1;
        b = mission_get_record(next);
        if (*b != -1) {
            if (*(s32 *)((u8 *)func_006C1008(func_L00_00702608(str_low[-0x21F0 / 4], next)) + 0x14) == 0) {
                mission_world_preload(*b);
            }
        }
    }
}
