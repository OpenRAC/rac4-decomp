/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x150];
    vu0_q f150;
    u8 pad160[0x2F0 - 0x160];
    s32 f2F0;
    u8 pad2F4[0x590 - 0x2F4];
    vu0_q f590;
    vu0_q f5A0;
} Hero;

typedef struct {
    u8 pad00[3];
    u8 f3;
    u8 pad04[9 - 4];
    u8 f9;
    s16 fA;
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
} SmokeData;

typedef struct {
    Hero *hero;
} HeroRef;

extern HeroRef D_0021E808;
extern u8 D_002239D0[4];
extern f32 func_00453B10(f32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00472690(void);
extern s32 func_00476518(s32, s32);
extern void func_00491FC8(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);
extern Particle *func_00492368(vu0_q *, f32, f32, f32, s32, vu0_q *, f32, s32, s32);
extern u8 *func_00492EC8(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern vu0_q func_L00_005EC1D0(f32, f32);

static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around a unit axis. */
static __inline__ void unit_quat(vu0_q *quat, vu0_q unit, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    unit_quat(quat, unit_of(axis), angle);
}

static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_004088B8(void *weapon, vu0_q *position) __attribute__((register_precision(s2, 128)));

/* The effects at the muzzle of a shock cannon's shot: a fan of smoke and embers around the aim, and two puffs of fire. */
void func_L01_004088B8(void *weapon, vu0_q *position) {
    vu0_q tilted, spawn, velocity, puff, raw;
    vu0_q spray, drift, center, quat, muzzle;
    Particle *smoke;
    SmokeData *data;
    f32 angle, x, y, z, size, pitch, yaw, scale;
    s32 i, j, spin, start, stop;

    set_to(&tilted, vu0_pack(vu0_pair_const(0x3E99999A, 0xBF800000), vu0_pair_const(0, 0x3F800000)));
    angle = 0.0f;
    muzzle = *position;
    turn_about(&tilted, D_0021E808.hero->f590, D_0021E808.hero->f5A0, 0.34906584f);
    spray = tilted;
    drift = 0;
    if (D_0021E808.hero->f2F0 != 0) {
        drift = D_0021E808.hero->f150;
        drift = vu0_scale_xyz(drift, vu0_const_x(0x3FD9999A));
    }
    center = vu0_add_xyz(muzzle, vu0_scale_xyz(D_0021E808.hero->f590, vu0_const_x(0x3ECCCCCD)));
    for (i = 0; i < 20; i++) {
        angle = func_00453B10(angle, func_004725D8(0.0f, 0.62831855f));
        velocity = vu0_scale_xyz(spray, vu0_float_x(func_004725D8(0.20000002f, 0.26666668f)));
        velocity = vu0_add_xyz(velocity, drift);
        x = func_00472630(0.0f, 0.3f);
        y = func_00472630(0.0f, 0.3f);
        z = func_00472630(0.0f, 0.3f);
        spawn = vu0_add_xyz(center, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        spin = func_00472630(1.0f, 2.0f);
        size = func_004725D8(0.2f, 0.75f);
        smoke = func_00492368(&spawn, 0.0f, 1.0f, 1.01f, spin, &D_0021E808.hero->f150, size * 210000.0f, 0x7FFFFFFF, 0);
        if (smoke != 0) {
            smoke->f3 = 0x48;
            smoke->fA = 60;
            smoke->f9 = 0x44;
            data = (SmokeData *)smoke->data;
            smoke->f30 = vu0_set_w(smoke->f30, vu0_w_bits(0x40A00000));
            data->f4 = 3;
            data->fA = 0x30;
            data->fB = smoke->fA;
        }
        spawn = vu0_add_xyz(center, func_L00_005EC1D0(0.0f, 0.6f));
        size = func_004725D8(0.3f, 2.0f);
        spawn = vu0_sub_xyz(spawn, velocity);
        func_00492EC8(&spawn, &velocity, 6, 0x6F, 0xAFAFAF, spin, size * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            unit_quat(&quat, D_0021E808.hero->f590, angle);
            spray = vu0_spin(tilted, vu0_scale_root2(quat));
        }
    }
    size = func_004725D8(8.0f, 12.0f) * 0.016666668f;
    tilted = vu0_scale_xyz(D_0021E808.hero->f590, vu0_float_x(size));
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        pitch = func_004725D8(0.2617994f, 1.3962634f);
        yaw = func_00472690();
        raw = func_004FE850(D_002239D0, scale * (func_004725D8(7.0f, 10.5f) * 0.016666668f), yaw, pitch);
        puff = raw; /* FAKEMATCH: a store that the next line replaces: without the copy the first w lane is gone and the function is 8 bytes short. */
        puff = vu0_add_xyz(raw, tilted);
        puff = vu0_add_z(puff, vu0_const_x(0x3D4CCCCE));
        start = func_00476518(0x4F007FFF, 0);
        stop = func_00476518(0x1F00007F, 0);
        func_00491FC8(position, &puff, start, stop, func_00472590(60, 120), 1, -1, -1, 0, scale * 40000.0f);
    }
}
