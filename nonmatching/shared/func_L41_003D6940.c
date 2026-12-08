/* BYTES 50/132 (19 words differ): VU0 loads/stores and branch slots differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L41_003D6940 nonmatching/shared/func_L41_003D6940.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 f0[0x200];
    u32 f200;
    u8 f204[0x18];
    s32 f21C;
} Type1;

typedef struct {
    u8 f0[0x10];
    vu0_q position;
    u8 f20[0x8C];
    Type1 *state;
} Type2;

extern u32 D_002204B0;
extern s32 func_L41_003D6530(Type2 *, const vu0_q *);
extern u32 func_00511298(u32);

u32 func_L41_003D6940(Type2 *object, s32 force) {
    Type1 *state = object->state;
    vu0_q position;

    if (state->f21C == -2) {
        return D_002204B0;
    }
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "qmtc2 %2, $vf2\n\t"
        "sqc2 $vf1, %0\n\t"
        "vaddx.z $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, %0"
        : "=m"(position)
        : "m"(object->position), "r"(0x3F000000));
    if ((state->f200 == D_002204B0 || force != 0) &&
        func_L41_003D6530(object, &position) != 0) {
        return func_00511298(D_002204B0);
    }
    return D_002204B0;
}
