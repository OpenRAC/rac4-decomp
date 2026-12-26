/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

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

extern Moby *moby_spawn(s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern void moby_set_rgb(Moby *, s32, s32, s32);
extern void moby_update_bounds(Moby *);
IntSetting bomblet_life_frames_min_l05 = {0xF0};
IntSetting bomblet_life_frames_max_l05 = {0x168};
IntSetting bomblet_arm_frames_l05 = {0x46};
FloatSetting bomblet_scale_l05 = {2.5f};
FloatSetting bomblet_heavy_scale_l05 = {2.5f};

/* Builds the moby's three axes from three Euler angles. */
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



/* Sets the x of a vector. */
static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

/* Sets the y of a vector. */
static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Writes the quaternion for a turn by `angle` about the second axis of a basis. */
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

    moby = moby_spawn(0xECE, 0x80);
    if (moby != 0) {
        moby->state = 0;
        basis = moby->basis;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        bomb = moby->vars;
        moby->position = *position;
        bomb->velocity = *velocity;
        bomb->life = rand_int(bomblet_life_frames_min_l05.value, bomblet_life_frames_max_l05.value);
        set_x(&bomb->spin, rand_range_signed(0.0f, 0.026179941f));
        set_y(&bomb->spin, rand_range(0.034906588f, 0.104719765f));
        set_z(&bomb->spin, rand_range_signed(0.0f, 0.0130899707f));
        moby->angle[0] = rand_angle();
        moby->angle[1] = rand_angle();
        moby->angle[2] = rand_angle();
        bomb->kind = kind;
        bomb->f2C = 0;
        euler_basis(moby, moby->angle);
        quat_from_axis(&bomb->spin, basis, -rand_range(0.0523598827f, 0.104719765f));
        bomb->arm = index + bomblet_arm_frames_l05.value;
        bomb->heavy = heavy;
        if (heavy != 0) {
            moby->scale *= bomblet_heavy_scale_l05.value;
        } else {
            moby->scale *= bomblet_scale_l05.value;
        }
        bomb->curve = projectile_path_alloc(moby, 0, 0, 1.0f, 1.0f, 1.0f);
        moby_get_rgb(moby, &r, &g, &b);
        if (r < 0x20 && g < 0x20 && b < 0x20) {
            moby_set_rgb(moby, 0x60, 0x60, 0x60);
        }
        bomb->f34 = 0.9f;
        moby->scale = moby->class_data->scale * 0.9f;
        moby_update_bounds(moby);
    }
    return moby;
}
