/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x50];
    vu0_q f50;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern vu0_q D_00390490[];

// Writes obj->fAC->f50 plus offset idx of D_00390490 to *out (x, y and z; w is f50's).
void func_L01_003D45A8(Type1 *obj, vu0_q *out, s32 idx)
{
    __asm__("vadd.xyz %0, %1, %2" : "=j"(*out) : "0"(obj->fAC->f50), "j"(D_00390490[idx]));
}
