/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q spawn_offset;
} SpriteSprayVars;

typedef struct {
    u8 pad00[0xAC];
    SpriteSprayVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} SpriteSprayMoby;

typedef struct {
    u8 pad00[0xD4];
    u8 *xD4;
} ParticleTextureTable;

extern ParticleTextureTable particle_texture_table;
extern void vector_random_flat(vu0_q *, f32);
extern f32 rand_range(f32 a0, f32 a1);
extern s32 color_mix(s32, s32, f32);
extern s32 color_mix(s32, s32, f32);
extern s32 rand_int(s32 a0, s32 a1);
extern s32 rand_below(s32 a0);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Turns a point and a velocity by a matrix. Both stand on one line: the compiler then sees the same vmove.w twice. */
static __inline__ void turn_both(vu0_q *point, vu0_q *velocity, const vu0_q *m) {
    s32 acc;

    *point = vu0_turn_xyz_acc(*point, m, acc); *velocity = vu0_turn_xyz_acc(*velocity, m, acc);
}

/* Throws three spinning sprites out of the moby along its matrix, with random speed, size and colour. */
void scoped_rifle_shot_spawn_sprites(SpriteSprayMoby *moby)
{
    SpriteSprayVars *vars = moby->vars;
    vu0_q position;
    vu0_q velocity;
    s32 i;
    u8 *particle;

    for (i = 0; i < 3; i++) {
        s32 color;
        s32 life;
        f32 size;
        f32 scale;
        f32 spread;

        vector_random_flat(&position, 0.4f);
        position = vu0_set_zf(position, vec_x(position));
        scale = rand_range(0.033333335f, 0.033333335f);
        velocity = vu0_scale_xyz(position, vu0_float_x(scale));
        spread = rand_range(0.0f, 30.0f);
        position = vu0_set_x(position, vu0_float_x(spread));
        turn_both(&position, &velocity, moby->basis);
        position = vu0_add_xyz(position, vars->spawn_offset);
        color = color_mix(0x80804020, 0x80808080, rand_range(0.0f, 1.0f));
        life = rand_int(50, 70);
        size = rand_range(0.35f, 0.625f);
        particle = particle_spawn_size_color_blend(&position, &velocity, life, rand_int(-2, 2), color, color & 0xFFFFFF,
                                 size * 210000.0f, 52500.0f, 0.3f, 0);
        if (particle != NULL) {
            particle[2] = particle_texture_table.xD4[0];
            particle[3] = rand_below(3) ? 0x48 : 0x44;
        }
    }
}
