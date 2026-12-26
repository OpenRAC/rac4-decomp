#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct Moby { char pad[0xBC]; s16 class_id; } Moby;
extern u8 trace_result_short[];
extern u8 *hero_pointers_short[];
extern void shot_update_target_point(s32 arg0, void *arg1);

// Picks the target object for vars, then copies a 16-byte value into marker.
s32 aim_marker_follow_trace(u8 *marker, u8 *vars) {
    u8 *trace = trace_result_short;
    Moby *hit_moby = *(Moby **)(trace + 0x18);
    if (hit_moby != 0) {
        if (hit_moby->class_id == 0x2510 || hit_moby->class_id == 0x2689) {
            return 0;
        }
        *(Moby **)(vars + 0x10) = hit_moby;
        if (hit_moby->class_id == 0x23F7) {
            s32 i;
            u8 **p = hero_pointers_short;
            u8 *e = *p;
            for (i = 0; i < 10; i++) {
                if (e != 0 && *(s32 *)(e + 0x2EF0) == *(s32 *)(vars + 0x10)) {
                    *(s16 *)(e + 0x412) = 0x32;
                }
                p++;
                e = *p;
            }
        }
        shot_update_target_point((s32)marker, vars);
        *(u128 *)(marker + 0x10) = *(u128 *)(vars + 0x30);
    } else {
        *(u128 *)(marker + 0x10) = *(u128 *)(trace + 0x20);
    }
    return 1;
}
