#include "common.h"
#include "names/levels.h"

// Store arg1 at pvar+0x342; in states 11-13 with pvar+0x48B set, send event 8, 6 or 1.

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
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *pvars;
} Type1;

extern void moby_set_state_level(Type1 *arg0, s32 arg1, s32 arg2);

/* Stores a byte at pvars +0x342 and, in states 11 to 13 with the flag at +0x48B set, moves the
   object on to state 8, 6 or 1 depending on its state and pvars. */
void func_L01_00491B90(Type1 *moby, u8 value) {
    Type2 *pvars = moby->pvars;

    pvars->f342 = value;
    if (pvars->f48B != 0 && (u32)(moby->state - 11) < 3) {
        pvars->f33C = 3;
        if (moby->state >= 12 && moby->state <= 13) {
            moby_set_state_level(moby, 8, -1);
        } else if (pvars->f460 != 0 && pvars->f470 != -1) {
            moby_set_state_level(moby, 6, -1);
        } else {
            moby_set_state_level(moby, 1, -1);
        }
    }
}
