/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x50];
    vu0_q f50;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

extern vu0_q repair_drone_orbit_points[];

// Writes moby->fAC->f50 plus offset index of `repair_drone_orbit_points` to *out (x, y and z; w is f50's).
void repair_drone_get_orbit_position(Type1 *moby, vu0_q *out, s32 index)
{
    __asm__("vadd.xyz %0, %1, %2" : "=j"(*out) : "0"(moby->fAC->f50), "j"(repair_drone_orbit_points[index]));
}
