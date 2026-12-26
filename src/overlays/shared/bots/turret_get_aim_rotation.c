#include "common.h"
#include "names/levels.h"

// The 16-byte value at +0xF0 of the object linked at pvar+0x320, or pvar+0x5E0 when there is none.

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec __attribute__((aligned(16)));

typedef struct Type3 {
    char _p0[0xF0];
    Vec fF0;
} Type3;

typedef struct Type2 {
    char _p0[0x320];
    Type3 *target;
    char _p324[0x5E0 - 0x324];
    Vec f5E0;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Returns the vector at +0xF0 of the target moby in pvars +0x320 (probably its rotation), or the
   one at pvars +0x5E0 when there is no target. */
Vec turret_get_aim_rotation(Type1 *moby) {
    Type2 *pvars = moby->pvars;

    if (pvars->target != 0) {
        return pvars->target->fF0;
    }
    return pvars->f5E0;
}
