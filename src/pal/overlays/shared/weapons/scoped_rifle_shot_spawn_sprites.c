/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xD4];
    u8 *xD4;
} ParticleTable;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} EmitterVars;

typedef struct {
    u8 pad0[0xAC];
    EmitterVars *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Emitter;

extern ParticleTable particle_texture_table;

extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void vector_random_flat(vu0_q *, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/*
 * vu0_turn_xyz on a vector in memory, with the accumulator of the caller, so that two
 * rotations in a row stay in order.
 */
#define rotate(v, m, acc)                                                                          \
    __extension__({                                                                                \
        vu0_q v_ = *(v), r_;                                                                       \
        __asm__("vmove.w %0, $vf0" : "=j"(r_));                                                    \
        __asm__("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v_));                     \
        __asm__("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v_));          \
        __asm__("vmaddz.xyz %0, %2, %3z"                                                           \
                : "=j"(r_) : "l"(acc), "j"((m)[2]), "j"(v_), "0"(r_));                             \
        *(v) = r_;                                                                                 \
    })

/* Turns two vectors by the same matrix. */
static __inline__ void rotate_two(vu0_q *a, vu0_q *b, const vu0_q *m) {
    s32 acc;

    rotate(a, m, acc), rotate(b, m, acc);
}

/* Sprays three particles out of the emitter, in a narrow cone along its x axis. */
void scoped_rifle_shot_spawn_sprites(Emitter *emitter) {
    vu0_q position;
    vu0_q velocity;
    EmitterVars *vars = emitter->vars;
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 color, life, spin;
        f32 speed, reach, size;
        u8 *particle;

        vector_random_flat(&position, 0.4f);
        position = vu0_set_z(position, vu0_float_x(vec_x(position)));
        speed = rand_range_pal(0.040000003f, 0.040000003f);
        velocity = vu0_scale_xyz(position, vu0_float_x(speed));
        reach = rand_range_pal(0.0f, 30.0f);
        position = vu0_set_x(position, vu0_float_x(reach));
        rotate_two(&position, &velocity, emitter->matrix);
        position = vu0_add_xyz(position, vars->position);
        color = color_mix_pal(0x80804020, 0x80808080, rand_range_pal(0.0f, 1.0f));
        life = rand_int_pal(0x2A, 0x3A);
        size = rand_range_pal(0.35f, 0.625f);
        spin = rand_int_pal(-2, 2);
        particle = particle_spawn_size_color_blend(&position, &velocity, life, spin, color, color & 0xFFFFFF,
                                 size * 210000.0f, 52500.0f, 0.3f, 0);
        if (particle) {
            particle[2] = particle_texture_table.xD4[0];
            particle[3] = rand_below_pal(3) ? 0x48 : 0x44;
        }
    }
}
