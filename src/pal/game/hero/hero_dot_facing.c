/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
#include "vu0.h"
#include "names/pal/game.h"

extern void hero_get_point_ahead(s32, u8 *, u8 *, f32);

/* Returns the dot product of a vector with the unit step ahead of the hero from `hero_get_point_ahead`:
   how much of the vector lies along the way he faces. */
f32 hero_dot_facing(s32 hero, vu0_q vector) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    vu0_q vec1;
    u8 *ptr2;
    vu0_q vec3;
    vu0_q vec4;
    f32 result;

    vec1 = vu0_from_quad(vector);
    ptr2 = (scratch + 0x10);
    *(vu0_q *)(scratch + 0x10) = ((vu0_q)0);
    hero_get_point_ahead(hero, ptr2, ptr2, 1.0f);
    vec3 = *(vu0_q *)(scratch + 0x10);
    vec4 = vu0_sum_scheduled_xyz(vu0_mul(vec1, vec3), vu0_ones());
    result = vu0_read_x(vec4);
    *(vu0_q *)(scratch) = vec4;
    return result;
}
