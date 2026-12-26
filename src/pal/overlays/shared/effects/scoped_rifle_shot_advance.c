#include "vu0.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    vu0_q *velocity;
} Type1;

// Adds the vector at fAC to f10 (x, y and z; w is kept).
vu0_q scoped_rifle_shot_advance(Type1 *obj)
{
    vu0_q from = obj->position;

    __asm__ __volatile__(
        "qmtc2.ni %1, $vf1\n"
        "lqc2 $vf2, %2\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : "=m"(obj->position) : "r"(from), "m"(*obj->velocity) : "vf1", "vf2");
    return from;
}
