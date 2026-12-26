#include "common.h"

typedef struct {
    char _p0[0x8];
    f32 value;
    char _pC[0x1C];
    s32 frames_left;
    u8 changed;
} HudValueFlash;

extern HudValueFlash D_00331880;

/* When the float at D_00331880+8 changes, stores the new value, sets a 30 count and raises a
   flag. */
void func_L01_005F6C60(f32 value) {
    if (D_00331880.value != value) {
        D_00331880.frames_left = 0x1E;
        D_00331880.value = value;
        D_00331880.changed = 1;
    }
}
