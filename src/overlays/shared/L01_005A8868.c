/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "vu0.h"

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
} Type1;

extern f32 func_004539F0(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern s32 D_002239D0;

// Returns target offset by a random vector: its length between half of dist and dist,
// its heading within a quarter turn either side of the heading from obj to target.
vu0_q func_L01_005A8868(Type1 *obj, vu0_q target, f32 dist)
{
    vu0_q delta;
    vu0_q offset;
    vu0_q result;
    f32 heading;
    f32 length;

    __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(target), "j"(obj->f10));
    heading = func_004539F0(vec_x(delta), vec_y(delta));
    heading = func_00453B10(heading, func_004725D8(-1.5707964f, 1.5707964f));
    length = func_004725D8(dist * 0.5f, dist);
    offset = func_004FE8D8(&D_002239D0, length, heading);
    __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(target), "j"(offset));
    return result;
}
