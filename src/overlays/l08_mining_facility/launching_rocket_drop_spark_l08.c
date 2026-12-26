/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
} Moby;

extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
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
    moby_joint_world_position(moby, 1, &position);
    x = rand_range(0.0f, 0.1f) * 0.016666668f;
    y = rand_range(0.0f, 0.1f) * 0.016666668f;
    z = rand_range(-1.0f, -5.0f) * 0.016666668f;
    velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
    part = particle_spawn_size_color_blend(&position, &velocity, (s32)(scale * 10.0f), rand_int(-2, 2), 0x7F407FFF, 0x407FFF, 0,
                         scale * 0.75f * 210000.0f, 52500.0f, -0.0027222224f);
    if (part != 0) {
        part[9] = 0xF2;
        part[2] = rocket_drop_spark_particle_textures[0][3];
    }
}
