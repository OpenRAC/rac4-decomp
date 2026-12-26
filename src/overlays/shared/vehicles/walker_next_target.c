#include "common.h"
#include "names/levels.h"

extern void moby_get_aim_point(int, void *, int);

/* Picks the next non-empty lock-on target slot round-robin, advances the cursor at +0x377 and
   calls `moby_get_aim_point` on the target with `position`. Returns the target, or 0. */
s32 walker_next_target(s32 ignored, u8 *vars, void *position) {
    s32 i;
    s32 *targets = (s32 *)(vars + 0x378);
    s32 slot;
    s32 target;
    for (i = 0; i < 6; i++) {
        slot = (i + vars[0x377]) % 6;
        target = *(s32 *)((u8 *)targets + (slot << 2));
        if (target != 0) {
            vars[0x377] = (slot + 1) % 6;
            moby_get_aim_point(target, position, 0);
            return target;
        }
    }
    return 0;
}
