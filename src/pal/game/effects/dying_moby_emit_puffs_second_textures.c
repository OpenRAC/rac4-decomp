/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 moby_collect_volumes(Moby *, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern vu0_q vector_random_in_box(f32);
extern void particle_spawn_tumbling_puff_second_textures(vu0_q *, void *, s32, u8, f32, f32);
extern s32 D_L00_00222390;

/* Five effects for each shape that `moby_collect_volumes` lists: round the first point if its w is 0, else at a random place between the two points. */
void dying_moby_emit_puffs_second_textures(Moby *moby)
{
    f32 light = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
    s32 count = moby_collect_volumes(moby, 0);
    s32 i, j;

    for (i = 0; i < 5; i++) {
        if (count != 0) {
            vu0_q *p = (vu0_q *)0x70000000;

            for (j = 0; j < count; j++, p += 2) {
                f32 size = vec_w(p[0]);
                vu0_q a, b, shift;

                if (size == 0.0f) {
                    Vec4 position, offset;
                    f32 scale;

                    position.q = p[0];
                    a = vu0_set_w(position.q, vu0_unit_r());
                    position.q = a;
                    vector_random_speed_pal(&offset.q, 0.0f, size);
                    b = vu0_add_xyz(position.q, offset.q);
                    position.q = b;
                    scale = rand_range_pal(0.7f, 1.0f) * size;
                    particle_spawn_tumbling_puff_second_textures(&position.q, &D_L00_00222390, 0x7D, rand_below_pal(2), scale, light);
                } else {
                    Vec4 position;
                    f32 scale, amount;

                    a = vu0_set_w(p[0], vu0_unit_r());
                    b = p[1];
                    amount = rand_range_pal(0.0f, 1.0f);
                    b = vu0_set_w(b, vu0_unit_r());
                    position.q = vu0_lerp_xyz(a, b, vu0_float_x(amount));
                    shift = vector_random_in_box(size * 0.4f);
                    position.q = vu0_add_xyz(position.q, shift);
                    scale = rand_range_pal(0.7f, 1.0f) * size;
                    particle_spawn_tumbling_puff_second_textures(&position.q, &D_L00_00222390, 0x7D, rand_below_pal(2), scale, light);
                }
            }
        }
    }
}
