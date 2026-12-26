/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

extern u8 *particle_alloc(s32);
extern s32 random_next_int(void);
extern f32 rand_range(f32, f32);
extern s32 font_get_line_metrics_level(s32, s32, f32);
extern u8 *platform_spark_particle_textures[];

typedef struct {
    s32 *col;
    s16 *size;
    s16 *life;
    s32 pad0C;
    s32 w10;
    f32 speed;
} SparkParticleSpec;

/* Spawns a particle at a random point along the direction, with colour and size lerped by the same fraction. */
u8 *platform_spark_particle_spawn_l07(vu0_q *position, vu0_q *direction, SparkParticleSpec *spec, s32 blend_flag, s32 user_value) {
    u8 *particle = particle_alloc(0x56);
    u8 *motion;
    f32 fraction;
    f32 mix;

    if (particle != 0) {
        particle[9] = 0xA0;
        particle[3] = blend_flag != 0 ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = *platform_spark_particle_textures[0];
        particle[8] = random_next_int();
        fraction = rand_range(0.0f, 1.0f);
        mix = fraction / (f32)(spec->life[1] - spec->life[0]);
        *(s32 *)(particle + 4) = font_get_line_metrics_level(spec->col[0], spec->col[1], mix);
        *(f32 *)(particle + 0xC) = ((f32)spec->size[0] + mix * (f32)(spec->size[1] - spec->size[0])) * 1000.0f;
        *(vu0_q *)(particle + 0x10) = vu0_add_xyz(*position, vu0_scale_xyz(*direction, vu0_float_x(fraction)));
        *(s16 *)(particle + 0xA) = spec->w10 - (fraction > 0.5f);
        motion = particle + 0x20;
        *(vu0_q *)motion = vu0_scale_xyz(*direction, vu0_float_x(fraction * spec->speed));
        *(s32 *)(motion + 0x18) = user_value;
        *(SparkParticleSpec **)(motion + 0x10) = spec;
        *(s16 *)(motion + 0x14) = 0;
    }
    return particle;
}
