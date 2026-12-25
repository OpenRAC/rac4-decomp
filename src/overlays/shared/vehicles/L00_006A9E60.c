#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;

/* 1 when `current_level` is in 0x15..0x23 or in 0x3D..0x4B. */
s32 func_L00_006A9E60(void) {
    s32 v = current_level;
    if ((u32)(v - 0x15) < 0xF) {
        return 1;
    }
    return (u32)(v - 0x3D) < 0xF;
}
