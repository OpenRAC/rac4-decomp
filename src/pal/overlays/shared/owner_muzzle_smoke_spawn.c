/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x23];
    u8 alpha;
    u8 pad24[0xD];
    u8 f31;
    u8 pad32[0x8E];
    vu0_q rows[4];
} Moby;

typedef struct {
    u8 pad0[0x170];
    Moby *source_moby;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Owner;

typedef struct {
    u32 color;
    s32 age;
    s16 spin_rate;
    u8 alpha;
    u8 life;
    f32 growth;
} SmokeVars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    SmokeVars vars;
    vu0_q drift;
} SmokeParticle;

extern u8 *particle_texture_table[];
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern SmokeParticle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);

typedef struct { u8 value; } Byte;

/* Lets ten puffs of smoke out of the moby's muzzle, scattered over an area of the given scale. offset is read before it is set, as on the disc: only its w is left. */
void owner_muzzle_smoke_spawn(Owner *owner, f32 scale) {
    vu0_q bone[4];
    vu0_q turned[1];
    vu0_q position;
    vu0_q drift;
    vu0_q offset;
    Vars *vars = owner->vars;
    s32 i;

    if (vars->source_moby->f31 && vars->source_moby->alpha) {
        moby_joint_world_matrix_pal(vars->source_moby, 12, bone);
        for (i = 0; i < 10; i++) {
            SmokeParticle *smoke;

            moby_joint_world_position_pal(vars->source_moby, 12, &position);
            offset = vu0_set_z(offset, vu0_float_x(rand_range_signed_pal(scale * -0.4f, scale * 0.4f)));
            offset = vu0_set_x(offset, vu0_float_x(rand_range_signed_pal(scale * -0.4f, scale * 0.4f)));
            offset = vu0_set_y(offset, vu0_const_x(0));
            offset = vu0_turn(offset, vars->source_moby->rows);
            position = vu0_add_xyz(position, offset);
            rand_range_pal(scale * 0.5f * 0.020000001f, scale * 0.020000001f);
            rand_range_signed_pal(0.0f, 1.3962634f);
            { vu0_q xy = vu0_xy_const(0, 0x3DCCCCCD); vu0_q zw = vu0_z_const(0); drift = vu0_join(xy, zw); }
            turned[0] = vu0_turn4(drift, bone); drift = turned[0];
            smoke = particle_spawn_drifting_smoke(&position, 0.0f, 1.0f, 1.01f, scale * 210000.0f, -1, &drift, 0x307F7F7F, 0);
            if (smoke) {
                SmokeVars *puff = &smoke->vars;
                f32 weight;
                Byte alpha;
                u32 level;

                smoke->color = 0x40404040; smoke->render = 0x48; smoke->kind = 0x34;
                smoke->life = (rand_int_pal(5, 10) * 5 + 2) / 6;
                weight = (rand_int_pal(1, 5) * 5 + 2) / 6;
                smoke->drift = vu0_set_w(smoke->drift, vu0_w_float(weight));
                puff->age = 3;
                alpha.value = vars->source_moby->alpha;
                level = alpha.value;
                if (level >= 0x80) {
                    alpha.value = 0x7F;
                }
                puff->alpha = alpha.value;
                puff->life = smoke->life;
                smoke->texture = particle_texture_table[91][0];
            }
        }
    }
}
