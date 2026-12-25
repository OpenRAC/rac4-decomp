#include "common.h"

typedef struct {
    u8 pad0[0x64];
    f32 f64;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

u8 *D_00220B70 = 0;

/* The float at +0x64 of the current object's data, or 1.0 when there is no object. */
f32 func_L01_003CCFF0(void)
{
    Type1 *obj = (Type1 *)D_00220B70;

    if (obj == 0)
        return 1.0f;
    return obj->fAC->f64;
}
