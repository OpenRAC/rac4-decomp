#include "common.h"

// Store arg1 at pvar+0x342; in states 14-17 with pvar+0x48B set, send event 0x12, 0xC, 8 or 1.

typedef struct Type2 {
    char _p0[0x33C];
    s32 f33C;
    char _p340[0x342 - 0x340];
    u8 f342;
    char _p343[0x460 - 0x343];
    u8 f460;
    char _p461[0x470 - 0x461];
    s32 f470;
    char _p474[0x48B - 0x474];
    u8 f48B;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    Type2 *fAC;
} Type1;

extern void func_L01_00591BD8(Type1 *arg0, s32 arg1, s32 arg2);

/* Stores the value at pvar 0x342; in states 14 to 17 with pvar 0x48B set, picks the next state
   from the current one and the pvars. */
void func_L01_004C1108(Type1 *moby, u8 value) {
    Type2 *pvars = moby->fAC;

    pvars->f342 = value;
    if (pvars->f48B != 0 && (u32)(moby->f20 - 14) < 4) {
        pvars->f33C = 3;
        if (moby->f20 == 17) {
            func_L01_00591BD8(moby, 0x12, -1);
        } else if (moby->f20 == 14 || moby->f20 == 16) {
            func_L01_00591BD8(moby, 0xC, -1);
        } else if (pvars->f460 != 0 && pvars->f470 != -1) {
            func_L01_00591BD8(moby, 8, -1);
        } else {
            func_L01_00591BD8(moby, 1, -1);
        }
    }
}
