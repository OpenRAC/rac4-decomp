#include "common.h"
/* Returns 1 when the spawner's travel progress is at least 1. */
s32 func_L05_004C1FC8(void *spawner) {
    s32 done;

    done = 1;
    if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(spawner) + 0xAC))) + 0x10)) >= 1.0f)) {
        done = 0;
    }
    return done;
}
