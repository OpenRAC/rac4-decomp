#include "common.h"

// Copy pvar+0x54 (when at least 2) and pvar+0x58 (as a float, when set) into params.

typedef struct Type3 {
    s32 f0;
    char _p4[0x18 - 0x4];
    f32 f18;
} Type3;

typedef struct Type2 {
    char _p0[0x54];
    s32 f54;
    u8 f58;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Overrides two fields of a parameter block with the moby's own settings: the word at pvars
   +0x54 when at least 2, and the byte at +0x58 as a float when set. */
void func_L01_0048F2A0(Type1 *moby, Type3 *params) {
    Type2 *pvars = moby->fAC;

    if (pvars->f54 >= 2) {
        params->f0 = pvars->f54;
    }
    if (pvars->f58 != 0) {
        params->f18 = pvars->f58;
    }
}
