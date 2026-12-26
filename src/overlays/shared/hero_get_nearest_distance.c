/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Player {
    u8 pad[0xA0];
    vu0_q pos;
    u8 padB0[0x25BD];
    u8 active;
} Player;

extern Player *hero_pointers_l01[];

/* Distance from p[1] to the nearest active player, capped at 1000. */
f32 hero_get_nearest_distance(vu0_q *p)
{
    vu0_q scratch[2], ones;
    Player *pl;
    f32 best = 1000.0f;
    f32 dist;
    int i;

    /* ones = (1, 1, 1, 1) */
    ones = vu0_ones();
    pl = hero_pointers_l01[0];
    for (i = 0; i < 10; pl = hero_pointers_l01[++i]) {
        if (pl && pl->active) {
            /* d = pos - p[1] */
            vu0_q d = vu0_sub_xyz(pl->pos, p[1]);
            /* square each lane */
            d = vu0_mul(d, d);
            /* scratch[1].x = sqrt(d.x + d.y + d.z) */
            scratch[1] = vu0_sqrt_x(&scratch[0], vu0_reduce_xyz(d, ones));
            /* move the root to an FPU register */
            dist = vu0_read_x(scratch[1]);
            if (dist < best) {
                best = dist;
            }
        }
    }
    return best;
}
