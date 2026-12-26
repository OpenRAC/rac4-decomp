/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_angle(void);
extern f32 math_random_curved_scale(f32);
/* Stores a level vector of random direction and the length for a. */
void vector_random_flat(vu0_q *out, f32 a) {
    f32 angle = rand_angle();
    f32 length = math_random_curved_scale(a);
    f32 r[2];
    s32 vf15;
    vu0_sin_cos(angle, r, vf15);
    *out = vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0));
}
