/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern f32 math_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern s32 D_002239D0;

// Returns target offset by a random vector: its length between half of dist and dist,
// its heading within a quarter turn either side of the heading from obj to target.
vu0_q vector_random_offset_near_target(Moby *obj, vu0_q target, f32 dist)
{
    vu0_q delta;
    vu0_q offset;
    vu0_q result;
    f32 heading;
    f32 length;

    __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(target), "j"(obj->position));
    heading = math_atan2(vec_x(delta), vec_y(delta));
    heading = angle_add(heading, rand_range(-1.5707964f, 1.5707964f));
    length = rand_range(dist * 0.5f, dist);
    offset = vector_level_from_angle(&D_002239D0, length, heading);
    __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "0"(target), "j"(offset));
    return result;
}
