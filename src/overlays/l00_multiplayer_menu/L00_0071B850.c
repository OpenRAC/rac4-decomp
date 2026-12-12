/* Finished by Claude (Opus 5.5) on 2026-12-10 alongside the local P40 run (whose permuter found `i < obj->fAC`); not by the local model alone. */
#include "common.h"

typedef struct { s32 f0; s32 f4; } E_0071B850;
typedef struct {
    u8 _p0[0xAC];
    s32 fAC;
    E_0071B850 *fB0[0x60];
    s32 f230;
} T_0071B850;

/* Walks the ring of fAC entries at fB0 backwards from IDX (f230 when IDX is -1, then 0); returns the first slot whose f4 is 4 or more, else -1. */
s32 func_L00_0071B850(T_0071B850 *obj, s32 idx) {
    s32 found = -1;
    s32 i;
    s32 j;
    s32 k;

    if (idx == -1) {
        idx = obj->f230;
    }
    if (idx == -1) {
        idx = 0;
    }
    for (i = 0; i < obj->fAC; i++) {
        j = i + 1;
        k = (idx - j + obj->fAC) % obj->fAC;
        if (obj->fB0[k]->f4 >= 4) {
            found = k;
            break;
        }
    }
    return found;
}
