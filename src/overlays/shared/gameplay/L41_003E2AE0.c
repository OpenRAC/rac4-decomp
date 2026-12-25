#include "common.h"

// Set pvar+0x0 to team when it changes, and copy it to +0x10/+0x12 of the linked moby's pvar.

typedef struct Type4 {
    char _p0[0x10];
    s16 f10;
    s16 f12;
} Type4;

typedef struct Type3 {
    char _p0[0xAC];
    Type4 *fAC;
} Type3;

typedef struct Type2 {
    u8 f0;
    char _p1[0x10 - 0x1];
    Type3 *f10;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Stores a new value, probably a team, in the moby's pvars and, when it changed, copies it to
   the two halfwords at +0x10 and +0x12 of the linked moby's pvars. */
void func_L41_003E2AE0(Type1 *moby, s32 team) {
    Type2 *pvars = moby->fAC;
    Type4 *linked_pvars;

    if (pvars != 0 && pvars->f0 != team) {
        pvars->f0 = team;
        if (pvars->f10 != 0) {
            linked_pvars = pvars->f10->fAC;
            if (linked_pvars != 0) {
                linked_pvars->f12 = team;
                linked_pvars->f10 = team;
            }
        }
    }
}
