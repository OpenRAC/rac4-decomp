#include "common.h"

extern s32 func_004B8F68(void *p);
extern s64 func_L01_004B8360(u8 *object);

// Returns 0.0 when the second check fails; otherwise 1.0, or 1 minus a ratio of two state words.
f32 func_L01_004B9048(u8 *a0) {
    u8 *s1;
    s32 t;
    f32 var;

    s1 = *(u8 **)(a0 + 0xAC);
    if (func_L01_004B8360(a0) != 0) {
        goto block_6;
    }
    if (func_004B8F68(a0) != 0) {
        return 0.0f;
    }
    t = *(s32 *)(s1 + 0x284);
    if (t != 0) {
        goto compute;
    }
block_6:
    return 1.0f;
compute:
    var = 1.0f - (*(f32 *)(s1 + 0x280) / (f32)t);
    return var;
}
