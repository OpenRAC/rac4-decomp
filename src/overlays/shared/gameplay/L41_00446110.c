#include "common.h"

// Store mode pad_type at pvar+0x0 and set the timer +0x78 to 60000 (modes 1, 2) or 30000.

typedef struct Type2 {
    s32 f0;
    char _p4[0x78 - 0x4];
    s32 f78;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Sets the weapon pad's type and its delay in milliseconds: 60000 for types 1 and 2, 30000
   otherwise. */
void func_L41_00446110(Type1 *pad, s32 pad_type) {
    Type2 *pvars = pad->fAC;

    pvars->f78 = 30;
    pvars->f0 = pad_type;
    if (pad_type == 1) {
        pvars->f78 = 60;
    } else if (pad_type == 2) {
        pvars->f78 = 60;
    }
    pvars->f78 *= 1000;
}
