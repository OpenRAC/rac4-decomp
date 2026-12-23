/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct Type2 {
    u8 pad0[0x200];
    s32 f200;
    u8 pad204[0x18];
    s32 f21C;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern s32 D_002204B0;
extern s32 func_L41_003D6530(Type1 *obj, vu0_q *pos);
extern u32 func_00511298(s32 arg0);

// Raises a copy of the object position by 0.5 in z and, when fAC->f200 is D_002204B0 or force is set, looks
// it up with func_L41_003D6530; returns func_00511298 of a hit, else D_002204B0 (also when fAC->f21C is -2).
s32 func_L41_003D6940(Type1 *obj, s32 force)
{
    Type2 *sub = obj->fAC;
    s32 id = sub->f200;
    vu0_q half;
    vu0_q pos;
    s32 found;

    if (sub->f21C == -2) {
        return D_002204B0;
    }
    pos = obj->f10;
    __asm__("qmtc2 %1, %0" : "=j"(half) : "r"(0x3F000000)); /* 0.5f */
    __asm__("vaddx.z %0, %1, %2x" : "=j"(pos) : "0"(pos), "j"(half));
    if (id == D_002204B0 || force != 0) {
        found = func_L41_003D6530(obj, &pos);
        if (found != 0) {
            return func_00511298(found);
        }
    }
    return D_002204B0;
}
