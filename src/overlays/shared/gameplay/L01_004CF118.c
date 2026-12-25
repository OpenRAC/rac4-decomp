#include "common.h"
typedef struct VT { f32 (*fn)(void *); } VT;
typedef struct P { char _p[0xC]; void *fC; VT *f10; } P;
typedef struct O { char _p[0xAC]; P *fAC; } O;
/* Returns 1 when the linked object's progress callback reports 1.0 or more, else 0. */
s32 func_L01_004CF118(O *moby) {
    s32 result = 0;
    P *pvars = moby->fAC;
    if (pvars) {
        if (pvars->f10 && pvars->fC) {
            if (pvars->f10->fn(pvars->fC) >= 1.0f) result = 1;
        }
    }
    return result;
}
