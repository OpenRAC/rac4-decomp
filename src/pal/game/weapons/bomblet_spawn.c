/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 update_dist;
    u8 f31;
    s16 draw_dist;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    struct Bomblet *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Bomblet {
    vu0_q velocity;
    vu0_q spin;
    s16 life;
    s16 arm;
    s32 heavy;
    s32 curve;
} Bomblet;

extern Moby *moby_spawn_pal(s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 projectile_path_alloc(Moby *, f32, f32, f32, vu0_q *, void *);
extern void moby_update_bounds(Moby *);

s32 bomblet_arm_delay_frames = 0x46;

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



static __inline__ void quat_from_axis(vu0_q *quat, const vu0_q *m, f32 angle) {
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(m[1], lanes), vu0_clear(), lanes);
}

/* Drops an egg with a random life, a random pose and a slow random spin, at half its size. */
Moby *bomblet_spawn(vu0_q *position, vu0_q *velocity, s32 delay, s32 heavy) {
    Moby *moby;
    Bomblet *bomb;
    vu0_q *basis;

    moby = moby_spawn_pal(0x1C59, 0x80);
    if (moby != 0) {
        moby->state = 0;
        basis = moby->basis;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        bomb = moby->vars;
        moby->position = *position;
        bomb->velocity = *velocity;
        bomb->life = (rand_int_pal(0x168, 0x1F4) * 5 + 2) / 6;
        moby->flags |= 0x100;
        moby->angle[0] = rand_angle_pal();
        moby->angle[1] = rand_angle_pal();
        moby->angle[2] = rand_angle_pal();
        euler_basis(moby, moby->angle);
        quat_from_axis(&bomb->spin, basis, rand_range_pal(0.05235988f, 0.10471976f));
        bomb->arm = delay + (bomblet_arm_delay_frames * 5 + 2) / 6;
        bomb->heavy = heavy;
        moby->scale *= 0.35f;
        bomb->curve = projectile_path_alloc(moby, 1.0f, 1.0f, 1.0f, 0, 0);
        moby_update_bounds(moby);
    }
    return moby;
}
