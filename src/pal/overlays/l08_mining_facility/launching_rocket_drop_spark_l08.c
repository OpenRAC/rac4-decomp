/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
} Moby;

extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *rocket_drop_spark_particle_textures[];

/* Drops one falling spark from an object's joint, twice as large and lasting in state 2. */
void launching_rocket_drop_spark_l08(Moby *moby) {
    f32 scale;
    vu0_q position;
    vu0_q velocity;
    f32 x, y, z;
    u8 *part;

    scale = moby->state == 2 ? 2.0f : 1.0f;
    moby_joint_world_position_pal(moby, 1, &position);
    x = rand_range_pal(0.0f, 0.1f) * 0.020000001f;
    y = rand_range_pal(0.0f, 0.1f) * 0.020000001f;
    z = rand_range_pal(-1.0f, -5.0f) * 0.020000001f;
    velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
    part = particle_spawn_size_color_blend(&position, &velocity, (s32)((scale * 10.0f * 5.0f + 2.0f) / 6.0f), rand_int_pal(-2, 2), 0x7F407FFF, 0x407FFF, 0,
                         scale * 0.75f * 210000.0f, 52500.0f, -0.00392f);
    if (part != 0) {
        part[9] = 0xF2;
        part[2] = rocket_drop_spark_particle_textures[0][3];
    }
}
