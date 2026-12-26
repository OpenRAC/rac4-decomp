/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x10]; vu0_q pos; } Moby;
typedef struct { u8 pad0[0x2C]; u16 flags; } Info;
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, s32, f32);
extern Info *moby_get_damage_vars(Moby *);
extern Moby *sphere_hit_mobys[];

static __inline__ f32 dist2(vu0_q d) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(d), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}
static __inline__ s32 near_(f32 d, f32 lim) { return d < lim; }

/* Queries the mobys within 16 units and returns one whose class record has any of the flags
   0x38, or 0 when there is none. The best distance is never updated, so it returns the last such
   moby, not the closest. */
Moby *bouncing_shot_find_target(Moby *self) {
    s32 i;
    s32 count;
    s32 best = -1;
    f32 nearest;

    count = coll_test_sphere(&self->pos, 1, self, 0, 16.0f);
    nearest = 999999.0f;
    for (i = 0; i < count; i++) {
        if (sphere_hit_mobys[i] != 0) {
            Info *info = moby_get_damage_vars(sphere_hit_mobys[i]);
            if (info != 0) {
                if (info->flags & 0x38) {
                    vu0_q d = vu0_sub_xyz(self->pos, sphere_hit_mobys[i]->pos);

                    if (near_(dist2(d), nearest)) {
                        best = i;
                    }
                }
            }
        }
    }
    {
        Moby *result;
        if (best == -1) {
            result = 0;
        } else {
            result = sphere_hit_mobys[best];
        }
        return result;
    }
}
