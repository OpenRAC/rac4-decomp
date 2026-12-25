/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "vu0.h"
#include "names/game.h"

extern f32 *func_L05_004F2B90(u8 *);
extern f32 angle_add(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 D_002237D0[];

/* Returns the stored position at vars+0x440 plus an offset built from x and two angles added to
   the object's own angles. */
vu0_q func_L05_004F2930(u8 *moby, f32 x, f32 y, f32 z)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 *angles = func_L05_004F2B90(moby);
    vu0_q offset;
    vu0_q position;

    y = angle_add(y, angles[8]);
    z = angle_add(z, angles[9]);
    offset = vector_from_angles(D_002237D0, x, y, z);
    position = *(vu0_q *)(vars + 0x440);
    __asm__("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(offset));
    return position;
}
