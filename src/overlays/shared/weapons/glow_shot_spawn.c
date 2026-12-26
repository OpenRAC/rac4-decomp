/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 scale;
} GlowShotVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad34[0xAC - 0x34];
    GlowShotVars *vars;
    u8 padB0[0xB8 - 0xB0];
    void *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

typedef struct {
    u8 pad00[2];
    u8 sprite;
    u8 blend;
} Particle;

typedef struct {
    u8 pad00[0x5C];
    u8 *f5C;
    u8 pad60[0x88 - 0x60];
    u8 *f88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *f1A4;
} Sprites;

extern Moby *moby_spawn(s32, s32);
extern f32 math_atan2(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern Particle *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Sprites particle_texture_table;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* The length of v's x and y, through the stack. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Spawns a glowing shot moby at a point, turned along its velocity, with three pairs of sparks
   around it. Returns it, or 0. */
Moby *glow_shot_spawn(void *owner, vu0_q position, vu0_q velocity, f32 scale) {
    Moby *moby = moby_spawn(0x24E8, 0x20);

    if (moby != 0) {
        GlowShotVars *pvars;
        Particle *spark;
        s32 i, j, k;
        vu0_q reach;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->drawn = 0;
        moby->owner = owner;
        moby->position = position;
        moby->rotation[1] = -math_atan2(length_xy(velocity), vec_z(velocity));
        moby->rotation[2] = math_atan2(vec_x(velocity), vec_y(velocity));
        euler_basis(moby, moby->rotation);
        pvars = moby->vars;
        pvars->velocity = velocity;
        pvars->scale = scale;
        {
        vu0_q drift, start;
        reach = vu0_const_x(0x41200000);
        for (i = 0; i < 2; i++) {
            vector_random_speed(&drift, 0.035f, 0.05f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = particle_type_61_spawn(&start, &drift, rand_int(10, 30), 0x308020, rand_int(-1, -3), 0x80, 0, 0, 94500.0f, 199500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = rand_below(2) ? 0x48 : 0x44;
                spark->sprite = *particle_texture_table.f5C;
            }
        }
        for (j = 0; j < 2; j++) {
            vector_random_speed(&drift, 0.01f, 0.04f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = particle_type_61_spawn(&start, &drift, rand_int(10, 30), 0x308020, rand_int(-1, -3), 0x40, 0, 0, 73500.0f, 52500.0f, 0.006666667f);
            if (spark != 0) {
                spark->blend = rand_below(2) ? 0x48 : 0x44;
                spark->sprite = *particle_texture_table.f1A4;
            }
        }
        for (k = 0; k < 2; k++) {
            vector_random_speed(&drift, 0.01f, 0.03f);
            start = vu0_add_xyz(vu0_scale_xyz(drift, reach), moby->position);
            spark = particle_type_61_spawn(&start, &drift, rand_int(10, 30), 0x308020, rand_int(-1, -3), 0x40, 0, 0, 73500.0f, 31500.002f, 0.006666667f);
            if (spark != 0) {
                spark->blend = rand_below(2) ? 0x48 : 0x44;
                spark->sprite = *particle_texture_table.f88;
            }
        }
        }
    }
    return moby;
}
