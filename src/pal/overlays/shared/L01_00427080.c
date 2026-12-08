/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x70];
    vu0_q f70;
} Type1;

typedef struct Type2 {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type2;

extern vu0_q D_00396F10[];

// Stores obj->fAC->f70 plus offset vector `index` of D_00396F10 to out (x, y and z; w is f70's).
void func_L01_00427080(Type2 *obj, vu0_q *out, s32 index)
{
    vu0_q pos;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->fAC->f70), "j"(D_00396F10[index]));
    *out = pos;
}
