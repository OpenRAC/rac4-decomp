/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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
    u8 pad34[0x70 - 0x34];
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
    s32 f2C;
    s32 kind;
    f32 f34;
} Bomblet;

typedef struct {
    s32 value;
} IntSetting;

typedef struct {
    f32 value;
} FloatSetting;

extern Moby *moby_spawn_pal(s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern void moby_update_bounds(Moby *);
IntSetting D_0022210C = {0xF0};
IntSetting D_L05_00222110 = {0x168};
IntSetting D_0022212C = {0x46};
FloatSetting D_0022211C = {2.5f};
FloatSetting D_00222120 = {2.5f};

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



static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void quat_from_axis(vu0_q *quat, const vu0_q *m, f32 angle) {
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(m[1], lanes), vu0_clear(), lanes);
}

/* Drops a small bomb with a random life, a random roll and a random spin, and lightens it to a grey when its colour is nearly black. */
Moby *bomblet_spawn_l05(vu0_q *position, vu0_q *velocity, s32 index, s32 heavy, s32 kind) {
    Moby *moby;
    Bomblet *bomb;
    vu0_q *basis;
    s32 r, g, b;

    moby = moby_spawn_pal(0xECE, 0x80);
    if (moby != 0) {
        moby->state = 0;
        basis = moby->basis;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        bomb = moby->vars;
        moby->position = *position;
        bomb->velocity = *velocity;
        bomb->life = (rand_int_pal(D_0022210C.value, D_L05_00222110.value) * 5 + 2) / 6;
        set_x(&bomb->spin, rand_range_signed_pal(0.0f, 0.03141593f));
        set_y(&bomb->spin, rand_range_pal(0.041887905f, 0.12566371f));
        set_z(&bomb->spin, rand_range_signed_pal(0.0f, 0.015707964f));
        moby->angle[0] = rand_angle_pal();
        moby->angle[1] = rand_angle_pal();
        moby->angle[2] = rand_angle_pal();
        bomb->kind = kind;
        bomb->f2C = 0;
        euler_basis(moby, moby->angle);
        quat_from_axis(&bomb->spin, basis, -rand_range_pal(0.06283186f, 0.12566371f));
        bomb->arm = index + (D_0022212C.value * 5 + 2) / 6;
        bomb->heavy = heavy;
        if (heavy != 0) {
            moby->scale *= D_00222120.value;
        } else {
            moby->scale *= D_0022211C.value;
        }
        bomb->curve = projectile_path_alloc(moby, 0, 0, 1.0f, 1.0f, 1.0f);
        moby_get_rgb(moby, &r, &g, &b);
        if (r < 0x20 && g < 0x20 && b < 0x20) {
            moby_set_rgb_pal(moby, 0x60, 0x60, 0x60);
        }
        bomb->f34 = 0.9f;
        moby->scale = moby->class_data->scale * 0.9f;
        moby_update_bounds(moby);
    }
    return moby;
}
