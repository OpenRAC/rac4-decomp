#include "common.h"

typedef struct Type2 {
    u8 pad0[0x54];
    u8 f54;
} Type2;

typedef struct Type1 {
    u8 pad0[0x7E8];
    s32 f7E8[3];
    s32 f7F4;
    u8 pad7F8[0x2318 - 0x7F8];
    s32 f2318;
    u8 pad231C[0x25D4 - 0x231C];
    s32 f25D4;
    u8 pad25D8[0x2663 - 0x25D8];
    u8 f2663;
    u8 pad2664[0x2671 - 0x2664];
    u8 f2671;
    u8 pad2672[0x2E20 - 0x2672];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Type2 *f2EF0;
} Type1;

/* Returns 0 if f2663 is set; else 1 when the f2671/f2318/f25D4/arg1 and f7E8[arg1]/f7F4 tests pass, then 0 again for f25D4 15 with f2318 2, f2EF0->f54 0x3E, f2E20 <= 0, or listed f2318/f54 pairs. */
s32 func_L00_006BB8B0(Type1 *arg0, s32 arg1, s32 arg2)
{
    s32 ok;

    ok = 0;
    if (arg0->f2663 != 0) {
        return 0;
    }
    if ((arg0->f2671 == 2 && arg0->f2318 != 2) || (arg0->f2318 == 15 && arg0->f25D4 != 6 && arg1 == 0)) {
        if (arg0->f7E8[arg1] == 0 || arg0->f7F4 != 0) {
            ok = 1;
        }
    }
    if (ok != 0 && arg2 >= 22) {
        ok = 1;
    }
    if (arg0->f25D4 == 15 && arg0->f2318 == 2) {
        ok = 0;
    }
    if (arg0->f2EF0->f54 == 0x3E) {
        ok = 0;
    }
    if (arg0->f2E20 <= 0.0f) {
        ok = 0;
    }
    if ((arg0->f2318 == 6 || arg0->f2318 == 7 || arg0->f2318 == 3 || arg0->f2318 == 8 || arg0->f2318 == 9 || arg0->f2318 == 16)
        && (arg0->f2EF0->f54 == 0x5B || arg0->f2EF0->f54 == 0x5C)) {
        ok = 0;
    } else if (arg0->f2318 == 5 && (arg0->f2EF0->f54 == 0x5E || arg0->f2EF0->f54 == 0x5F)) {
        ok = 0;
    } else if (arg0->f2318 == 2 && arg0->f2EF0->f54 == 0x5D) {
        ok = 0;
    } else if ((arg0->f2318 == 10 || arg0->f2318 == 4) && (arg0->f2EF0->f54 == 0x60 || arg0->f2EF0->f54 == 0x61)) {
        ok = 0;
    }
    return ok;
}
