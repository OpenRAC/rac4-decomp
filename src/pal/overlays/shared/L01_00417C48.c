#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    vu0_q *fAC;
} Type1;

// Adds the vector at fAC to f10 (x, y and z; w is kept).
void func_L01_00417C48(Type1 *obj)
{
    __asm__ __volatile__(
        "qmtc2.ni %1, $vf1\n"
        "lqc2 $vf2, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(obj->f10) : "r"(obj->f10), "m"(*obj->fAC) : "vf1", "vf2");
}
