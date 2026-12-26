/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 pad0[0x70];
    vu0_q center;
} Type1;

typedef struct Type2 {
    u8 pad0[0xAC];
    Type1 *pvars;
} Type2;

extern vu0_q heal_unit_trail_offsets[];

// Stores obj->fAC->f70 plus offset vector `index` of `heal_unit_trail_offsets` to out (x, y and z; w is f70's).
void heal_unit_get_trail_point(Type2 *obj, vu0_q *out, s32 index)
{
    vu0_q pos;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->pvars->center), "j"(heal_unit_trail_offsets[index]));
    *out = pos;
}
