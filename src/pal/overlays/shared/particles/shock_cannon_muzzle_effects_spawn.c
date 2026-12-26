/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x150];
    vu0_q f150;
    u8 pad160[0x2F0 - 0x160];
    s32 f2F0;
    u8 pad2F4[0x590 - 0x2F4];
    vu0_q gun_basis;
    vu0_q gun_side_axis;
} Hero;

typedef struct {
    u8 pad00[3];
    u8 blend_mode;
    u8 pad04[9 - 4];
    u8 f9;
    s16 life;
    u8 pad0C[0x20 - 0xC];
    u8 data[0x10];
    vu0_q f30;
} Particle;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} MuzzleSmokeData;

typedef struct {
    Hero *hero;
} HeroRef;

extern HeroRef current_hero;
extern u8 D_00223220[4];
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 color_swap_channels_pal(s32, s32);
extern void particle_spawn_falling_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, s32, vu0_q *, f32, s32, s32);
extern u8 *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);

static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1, with the place of the result known before the copy; a zero vector stays zero. */
static __inline__ vu0_q unit_first(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn around an axis of any length. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    *quat = vu0_axis_quat(unit_first(axis), angle * 0.5f);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void shock_cannon_muzzle_effects_spawn(void *weapon, vu0_q *position) __attribute__((register_precision(s2, 128)));

/* The effects at the muzzle of a shock cannon's shot: a fan of smoke and embers around the aim, and two puffs of fire. */
void shock_cannon_muzzle_effects_spawn(void *moby, vu0_q *muzzle_position) {
    vu0_q tilted, spawn, velocity, puff, raw;
    vu0_q spray, drift, center, muzzle;
    Particle *smoke;
    MuzzleSmokeData *data;
    f32 angle, x, y, z, size, pitch, yaw, scale;
    s32 i, j, spin, start, stop;

    set_to(&tilted, vu0_pack(vu0_pair_const(0x3E99999A, 0xBF800000), vu0_pair_const(0, 0x3F800000)));
    angle = 0.0f;
    muzzle = *muzzle_position;
    turn_about(&tilted, current_hero.hero->gun_basis, current_hero.hero->gun_side_axis, 0.34906584f);
    spray = tilted;
    drift = 0;
    if (current_hero.hero->f2F0 != 0) {
        drift = current_hero.hero->f150;
        drift = vu0_scale_xyz(drift, vu0_const_x(0x3FD9999A));
    }
    center = vu0_add_xyz(muzzle, vu0_scale_xyz(current_hero.hero->gun_basis, vu0_const_x(0x3ECCCCCD)));
    for (i = 0; i < 20; i++) {
        angle = angle_add_pal(angle, rand_range_pal(0.0f, 0.62831855f));
        velocity = vu0_scale_xyz(spray, vu0_float_x(rand_range_pal(0.24000001f, 0.32000002f)));
        velocity = vu0_add_xyz(velocity, drift);
        x = rand_range_signed_pal(0.0f, 0.3f);
        y = rand_range_signed_pal(0.0f, 0.3f);
        z = rand_range_signed_pal(0.0f, 0.3f);
        spawn = vu0_add_xyz(center, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        spin = rand_range_signed_pal(1.0f, 2.0f);
        size = rand_range_pal(0.2f, 0.75f);
        smoke = particle_spawn_drifting_smoke(&spawn, 0.0f, 1.0f, 1.01f, spin, &current_hero.hero->f150, size * 210000.0f, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            smoke->blend_mode = 0x48;
            smoke->life = 50;
            smoke->f9 = 0x44;
            data = (MuzzleSmokeData *)smoke->data;
            smoke->f30 = vu0_set_w(smoke->f30, vu0_w_bits(0x40800000));
            data->f4 = 3;
            data->fA = 0x30;
            data->fB = smoke->life;
        }
        spawn = vu0_add_xyz(center, vector_random_components_in_range(0.0f, 0.6f));
        size = rand_range_pal(0.3f, 2.0f);
        spawn = vu0_sub_xyz(spawn, velocity);
        particle_spawn_fading_ember(&spawn, &velocity, 5, 0x6F, 0xAFAFAF, spin, size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            spray = vu0_spin(tilted, vu0_scale_root2(vu0_axis_quat(current_hero.hero->gun_basis, angle * 0.5f)));
        }
    }
    size = rand_range_pal(8.0f, 12.0f) * 0.020000001f;
    tilted = vu0_scale_xyz(current_hero.hero->gun_basis, vu0_float_x(size));
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        pitch = rand_range_pal(0.2617994f, 1.3962634f);
        yaw = rand_angle_pal();
        raw = vector_from_angles_pal(D_00223220, scale * (rand_range_pal(7.0f, 10.5f) * 0.020000001f), yaw, pitch);
        puff = raw;
        puff = vu0_add_xyz(puff, tilted);
        puff = vu0_add_z(puff, vu0_const_x(0x3D75C290));
        start = color_swap_channels_pal(0x4F007FFF, 0);
        stop = color_swap_channels_pal(0x1F00007F, 0);
        particle_spawn_falling_spark(muzzle_position, &puff, start, stop, rand_int_pal(50, 100), 1, -1, -1, 0, scale * 40000.0f);
    }
}
