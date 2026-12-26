/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[5];
    u8 layer;
} Particle;

extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern Particle *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern s32 D_00220438[2];
extern s32 draw_camera;
extern s32 quad_corners;
extern u8 *particle_texture_table[];

/* The sum of all four lanes of two vectors. */
static __inline__ vu0_q sum(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* A vector from its two pairs, (x, y) and (z, w). */
static __inline__ vu0_q joined(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Spawns two bursts of exhaust from joint 3 of the moby, eight sparks and one puff each; stops
   when `effect_sphere_is_visible` rejects an emitter point, probably a visibility test. */
void moby_exhaust_bursts_spawn(Moby *moby) {
    vu0_q joint_matrix[4];
    vu0_q offset[1], position, from, velocity, puff, drift;
    Particle *particle, *spark;
    f32 back, side;
    s32 n, i;
    s32 acc;

    if (moby == 0)
        return;
    back = -6.0f;
    side = 1.5f;
    for (n = 0; n < 2; n++) {
        side -= n * 3.0f;
        moby_joint_world_matrix(moby, 3, joint_matrix);
        position = joined(vu0_pair_mixed(back, side), vu0_z_const(0x3E99999A));
        offset[0] = vu0_turn4_acc(position, joint_matrix, &acc);
        position = offset[0];
        position = sum(offset[0], moby->position);
        if (effect_sphere_is_visible(&draw_camera, &position, 128.0f, 2.0f) != 1)
            return;
        for (i = 0; i < 8; i++) {
            f32 a = rand_range(-0.5f, 0.5f);
            f32 b = rand_range(-1.3f, 1.3f);
            offset[0] = vu0_turn4_acc(joined(vu0_xy_mixed(0.0f, a), vu0_z_float_q(b)), joint_matrix, &acc);
            from = sum(position, offset[0]);
            velocity = joined(vu0_xy_const(0xBE088889, 0), vu0_z_const(0));
            offset[0] = vu0_turn4_acc(velocity, joint_matrix, &acc);
            velocity = offset[0];
            D_00220438[0] |= 1;
            gs_set_blend_mode(&quad_corners, 1, 1, 1);
            spark = particle_type_61_spawn(&from, &velocity, rand_int(15, 40), 0xFF404050, 30, 0xFF, 0xFF,
                                         105000.0f, 0.0f, 0.0f, 2);
            if (spark)
                spark->layer = 0xF2;
        }
        for (i = 0; i < 1; i++) {
            f32 a = rand_range(-0.3f, 0.3f);
            f32 b = rand_range(-1.0f, 1.0f);
            offset[0] = vu0_turn4_acc(joined(vu0_xy_mixed(0.0f, a), vu0_z_float_q(b)), joint_matrix, &acc);
            puff = sum(position, offset[0]);
            drift = joined(vu0_xy_const(0xBD4CCCCE, 0), vu0_z_const(0));
            offset[0] = vu0_turn4_acc(drift, joint_matrix, &acc);
            drift = offset[0];
            particle = particle_spawn_size_color_blend(&puff, &drift, rand_int(15, 25), 1, 0x80305070, 0x00303030,
                                     147000.0f, 315000.0f, 0.0f, 1);
            if (particle) {
                particle->style = 0x48;
                {
                    u8 texture = particle_texture_table[97][0xE];
                    particle->layer = 0xF2;
                    particle->texture = texture;
                }
            }
        }
    }
}
