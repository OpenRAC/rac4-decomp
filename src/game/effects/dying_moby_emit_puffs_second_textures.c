/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

/* A collision shape: a capsule from start to end with the radius in start's w. */
typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

extern s32 D_002212B0[2];
extern s32 moby_collect_volumes(void *, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern vu0_q vector_random_in_box(f32);
extern void *particle_spawn_tumbling_puff_second_textures(vu0_q *, void *, s32, u8, f32, f32);

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Five times over, throws one particle from a random place in each collision shape of the moby. */
void dying_moby_emit_puffs_second_textures(Moby *moby) {
    f32 light = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
    s32 count = moby_collect_volumes(moby, 0);
    s32 pass, i;

    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            Shape *shape = (Shape *)0x70000000;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                f32 radius = vec_w(start);

                if (radius == 0.0f) {
                    vu0_q place, offset;
                    f32 size;

                    copy(&place, start);
                    place = vu0_set_w(place, vu0_unit_r());
                    vector_random_speed(&offset, 0.0f, radius);
                    place = vu0_add_xyz(place, offset);
                    size = rand_range(0.7f, 1.0f) * radius;
                    particle_spawn_tumbling_puff_second_textures(&place, D_002212B0, 150, rand_below(2), size, light);
                } else {
                    vu0_q place, offset;
                    f32 size;
                    vu0_q from = start;
                    vu0_q to = shape->end;
                    f32 t;
                    /* FAKEMATCH: the register of t in the vector unit is named. from (18 references, life 13) and part (9, life 6) both ask for $vf1;
                     * local-alloc ranks from first (5.54 against 4.5) and gives it $vf1, the disc has part there and from in $vf2. */
                    register vu0_q part __asm__("vf1");

                    from = vu0_set_w(from, vu0_unit_r());
                    t = rand_range(0.0f, 1.0f);
                    to = vu0_set_w(to, vu0_unit_r());
                    vu0_float_to(part, t);
                    place = vu0_lerp_xyz(from, to, part);
                    offset = vector_random_in_box(radius * 0.4f);
                    place = vu0_add_xyz(place, offset);
                    size = rand_range(0.7f, 1.0f) * radius;
                    particle_spawn_tumbling_puff_second_textures(&place, D_002212B0, 150, rand_below(2), size, light);
                }
            }
        }
    }
}
