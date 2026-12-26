/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

/* A collision shape: a sphere, or a capsule from start to end when end has a w. */
typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

extern s32 D_L00_00222390[2];
extern s32 moby_collect_volumes(void *, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern vu0_q vector_random_in_box(f32);
extern void *particle_spawn_tumbling_puff(vu0_q *, void *, s32, u8, f32, f32);

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Five times over, throws one particle from a random place in each collision shape of the moby. */
void dying_moby_emit_puffs(Moby *moby) {
    f32 light = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
    s32 count = moby_collect_volumes(moby, 0);
    s32 pass, i;

    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            Shape *shape = (Shape *)0x70000000;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                vu0_q end = shape->end;
                f32 radius = vec_w(start);

                if (vec_w(end) == 0.0f) {
                    vu0_q place, offset;
                    f32 size;

                    copy(&place, start);
                    place = vu0_set_w(place, vu0_unit_r());
                    vector_random_speed_pal(&offset, 0.0f, radius);
                    place = vu0_add_xyz(place, offset);
                    size = rand_range_pal(0.7f, 1.0f) * radius;
                    particle_spawn_tumbling_puff(&place, D_L00_00222390, 125, rand_below_pal(2), size, light);
                } else {
                    vu0_q place, offset;
                    f32 size;
                    vu0_q from = start;
                    vu0_q to = end;

                    from = vu0_set_w(from, vu0_unit_r());
                    to = vu0_set_w(to, vu0_unit_r());
                    place = vu0_lerp_xyz(from, to, vu0_float_x(rand_range_pal(0.0f, 1.0f)));
                    offset = vector_random_in_box(radius * 0.4f);
                    place = vu0_add_xyz(place, offset);
                    size = rand_range_pal(0.7f, 1.0f) * radius;
                    particle_spawn_tumbling_puff(&place, D_L00_00222390, 125, rand_below_pal(2), size, light);
                }
            }
        }
    }
}
