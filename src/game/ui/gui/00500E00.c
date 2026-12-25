#include "common.h"

/* Stores the manager's frame rate byte when it is below 61; returns 1 if stored. */
s32 func_00500E00(u8 *manager, u32 frame_rate) {
    s32 stored;

    stored = 0;
    if (frame_rate < 0x3DU) {
        stored = 1;
        *(u8 *)(*(u8 **)(manager + 4) + 0x84) = frame_rate;
    }
    return stored;
}
