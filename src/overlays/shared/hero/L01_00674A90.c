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
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Type2 *f2EF0;
} Type1;

/* Returns 0 if f2663 is set; else 1 when the f2671/f2318/f25D4/arg1 and f7E8[arg1]/f7F4 tests pass, then 0 again for f25D4 15 with f2318 2, f2EF0->f54 0x3E, f2E20 <= 0, or listed f2318/f54 pairs. */
s32 func_L01_00674A90(Type1 *hero, s32 arg1, s32 arg2)
{
    s32 allowed;

    allowed = 0;
    if (hero->f2663 != 0) {
        return 0;
    }
    if ((hero->f2671 == 2 && hero->f2318 != 2) || (hero->f2318 == 15 && hero->f25D4 != 6 && arg1 == 0)) {
        if (hero->f7E8[arg1] == 0 || hero->f7F4 != 0) {
            allowed = 1;
        }
    }
    if (allowed != 0 && arg2 >= 22) {
        allowed = 1;
    }
    if (hero->f25D4 == 15 && hero->f2318 == 2) {
        allowed = 0;
    }
    if (hero->f2EF0->f54 == 0x3E) {
        allowed = 0;
    }
    if (hero->health <= 0.0f) {
        allowed = 0;
    }
    if ((hero->f2318 == 6 || hero->f2318 == 7 || hero->f2318 == 3 || hero->f2318 == 8 || hero->f2318 == 9 || hero->f2318 == 16)
        && (hero->f2EF0->f54 == 0x5B || hero->f2EF0->f54 == 0x5C)) {
        allowed = 0;
    } else if (hero->f2318 == 5 && (hero->f2EF0->f54 == 0x5E || hero->f2EF0->f54 == 0x5F)) {
        allowed = 0;
    } else if (hero->f2318 == 2 && hero->f2EF0->f54 == 0x5D) {
        allowed = 0;
    } else if ((hero->f2318 == 10 || hero->f2318 == 4) && (hero->f2EF0->f54 == 0x60 || hero->f2EF0->f54 == 0x61)) {
        allowed = 0;
    }
    return allowed;
}
