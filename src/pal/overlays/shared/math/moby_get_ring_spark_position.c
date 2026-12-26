/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern vu0_q spark_glow_ring_offsets[];

// Writes the owner's position (fAC->f10) offset in x, y and z by table entry index; w is the position's.
void moby_get_ring_spark_position(Type1 *moby, vu0_q *out, s32 index)
{
    vu0_q target;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(target) : "0"(moby->fAC->f10), "j"(spark_glow_ring_offsets[index]));
    *out = target;
}
