/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern f32 bubble_hit_surface_threshold[];
extern void moby_set_state(u8 *, u8, s32);

/* Takes the dot product of the vector at pvars+0x80 with the given vector: at or under a
   threshold it switches the moby to state 6, else to state 8 with a new size factor. */
void bubble_hit_surface(u8 *moby, vu0_q normal, s32 use_dot) {
    union { vu0_q q; f32 x; } slot0;
    f32 size_factor;
    f32 threshold;
    u8 *vars;
    f32 dot_value;

    vu0_q vu, v, a, u;
    threshold = bubble_hit_surface_threshold[0];
    vars = *(u8 **)(moby + 0xAC);
    vu = vu0_ones();
    v = *(vu0_q *)(vars + 0x80);
    a = vu0_from_quad(normal);
    u = vu0_mul(v, a);
    slot0.q = vu0_sum_xyz(u, vu);
    dot_value = vec_x(slot0.q);
    if ((dot_value <= threshold) != 0) {
        *(u8 *)(vars + 0x40) = 2;
        moby_set_state(moby, 6, -1);
    } else {
        *(u8 *)(vars + 0x40) = 0;
        *(f32 *)(vars + 0x58) = 1.00300002f;
        if (use_dot != 0) {
            size_factor = (dot_value * 1.07000005f);
        } else {
            size_factor = 1.0f;
        }
        *(f32 *)(vars + 0x5C) = size_factor;
        moby_set_state(moby, 8, -1);
    }
}
