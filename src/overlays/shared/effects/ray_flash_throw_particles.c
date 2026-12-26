/* cflags: @stackargs @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern u8 *particle_texture_table[];
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

void ray_flash_throw_particles(Moby *moby, const vu0_q *position, const vu0_q *direction, s32 count, s32 color, s32 life, f32 near, f32 far, f32 small, f32 large, f32 spin, s32 fade, s32 sheet, s32 image) STACK_ARGS;

/* Throws particles from random points around a position, when that is near enough to be seen. */
void ray_flash_throw_particles(Moby *moby, const vu0_q *position, const vu0_q *direction, s32 count, s32 color, s32 life, f32 near, f32 far, f32 small, f32 large, f32 spin, s32 fade, s32 sheet, s32 image)
{
    vu0_q point, velocity;
    s32 i;

    if (camera_test_sphere(vu0_set_w(*position, vu0_w_float(far)), 64.0f, 0) == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        u8 *particle;
        f32 speed, low, high;
        s32 turn;

        vector_random_speed(&point, near, far);
        point = vu0_add_xyz(*position, point);
        speed = rand_range(0.1f, 1.0f);
        velocity = vu0_scale_xyz(*direction, vu0_float_x(speed));
        turn = rand_int(-1, 2);
        low = small * moby->scale * 210000.0f;
        high = large * moby->scale * 210000.0f;
        particle = particle_spawn_size_color_blend(&point, &velocity, color, turn, life, fade, 0, low, high, rand_range(spin * 1.5f, spin));
        if (particle != 0) {
            particle[9] = 0x22;
            particle[2] = particle_texture_table[sheet][image];
        }
    }
}
