/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
    u8 pad160[0x2F0 - 0x160];
    s32 f2F0;
    u8 pad2F4[0x590 - 0x2F4];
    vu0_q aim;
    vu0_q side;
} Hero;

typedef struct {
    u8 pad0[0x40];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

/* A streak of the blast. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
} Streak;

f32 D_L01_00221150 = 12.0f;
f32 D_L01_00221154 = 0.4f;
s32 D_L01_00221158 = 0x7F;
s32 D_L01_0022115C = 0x404040;
s32 D_L01_00221160 = 10;
f32 D_L01_00221164 = 0.95f;
f32 D_L01_00221168 = 12.0f;
f32 D_L01_0022116C = 16.0f;
f32 D_L01_00221170 = 0.75f;
f32 D_L01_00221174 = 1.5f;
f32 D_L01_00221178 = 500.0f;

extern f32 func_00454328(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern u8 *func_00493A18(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_L00_005EEBD0(f32, f32);
extern Streak *func_L01_005C7A80(vu0_q *, vu0_q *);
extern s32 func_L01_0067D0D8(Hero *);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Two halves put together. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Stores a vector and scales it to length 1. */
static __inline__ void set_unit(vu0_q *unit, vu0_q v, vu0_q *saved) {
    *unit = v;
    vu0_normalize_in(unit, saved);
}

/* Turns a vector the other way round by a quaternion. */
static __inline__ void turn_back(vu0_q *out, vu0_q v, vu0_q quat) {
    *out = vu0_spin_back(v, vu0_scale_root2(quat));
}

/* Stores the quaternion of a turn about a unit axis. */
static __inline__ void set_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    *quat = vu0_axis_quat(axis, angle * 0.5f);
}

/* Turns a vector by the axes of an object. */
static __inline__ void turn_by(vu0_q *v, const vu0_q *m) {
    vu0_q r = vu0_turn(*v, m);

    copy_to(v, &r);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q side, f32 angle, vu0_q *saved) {
    vu0_q quat, unit;
    vu0_q *to = &quat;

    set_unit(&unit, side, saved);
    set_quat(to, unit, angle);
    turn_back(out, v, quat);
}

/* The same with the axis by address. */
static __inline__ void turn_about_at(vu0_q *out, vu0_q v, const vu0_q *side, f32 angle, vu0_q *saved) {
    vu0_q quat, unit;
    vu0_q *to = &quat;

    set_unit(&unit, *side, saved);
    set_quat(to, unit, angle);
    turn_back(out, v, quat);
}

/* A quaternion times the root of 2, whose word stays in its register over a loop. */
static __inline__ vu0_q spin_quat(vu0_q v) {
    s32 word = vu0_root2_word();

    return vu0_scale_by_word(v, word);
}

/* FAKEMATCH: the disc saves $s2 and $s4, which hold the word of the root of 2, with sq. The words are 32-bit variables (their place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both.
 * The compiler drops the first attribute of a list, so $s2 is named twice. */
void func_L01_0041D950(Moby *moby) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s2, 128))) __attribute__((register_precision(s4, 128)));




/* Fires a blast: streaks in a cone along the aim, then embers in a second cone. */
void func_L01_0041D950(Moby *moby) {
    vu0_q saved[2];
    Hero *hero = moby->vars->hero;
    vu0_q axis;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q spray;
    vu0_q drift;
    f32 angle;
    s32 pieces;
    s32 i, n;

    if (hero == 0) {
        return;
    }
    angle = 0.0f;
    axis = join(vu0_pair_const_q(0x3E99999A, 0xBF800000), vu0_pair_const_q(0, 0x3F800000));
    turn_by(&axis, moby->basis);
    muzzle = vu0_add_xyz(moby->position, axis);
    moby->f67 = 5;
    turn_about_at(&axis, hero->aim, &hero->side, 0.34906584f, saved);
    spray = axis;
    pieces = func_L01_0067D0D8(hero) * 3 + 5;
    for (i = 0; i < pieces; i++) {
        Streak *streak;

        angle = func_00454328(angle, func_00472EB8(0.0f, 0.62831855f));
        velocity = vu0_scale_xyz(spray, vu0_float_x(func_00472EB8(0.120000005f, 0.36f)));
        streak = func_L01_005C7A80(&muzzle, &velocity);
        if (streak != 0) {
            velocity = vu0_scale_lit(spray, 0.75f);
            streak->f10 = vu0_add_xyz(muzzle, velocity);
            streak->f20 = muzzle;
            streak->f30 = vu0_set_w(streak->f30, vu0_w_bits(0x40000000));
            streak->f10 = vu0_set_w(streak->f10, vu0_w_bits(0x3D4CCCCD));
            streak->f20 = vu0_set_w(streak->f20, vu0_w_bits(0x3F000000));
            streak->f4 = 0x307F7F7F;
            streak->fC = 0x307F7F7F;
        }
        if (fabs_asm(angle) > 1e-5f) {
            spray = vu0_spin(axis, spin_quat(vu0_axis_quat(hero->aim, -angle * 0.5f)));
        }
    }
    angle = 0.0f;
    turn_about(&axis, hero->aim, hero->side, D_L01_00221150 * 0.017453292f, saved);
    spray = axis;
    drift = 0;
    if (hero->f2F0 != 0) {
        drift = vu0_scale_xyz(hero->f150, vu0_const_x(0x3FD9999A));
    }
    for (n = 0; n < pieces; n++) {
        vu0_q place;
        s32 life;
        s32 spin;
        f32 size;

        angle = func_00454328(angle, func_00472EB8(0.0f, 0.62831855f));
        velocity = vu0_scale_xyz(spray, vu0_float_x(func_00472EB8(D_L01_00221168 * 0.020000001f, D_L01_0022116C * 0.020000001f)));
        velocity = vu0_add_xyz(velocity, drift);
        life = (D_L01_00221160 * 5 + 2) / 6;
        spin = func_00472F10(1.0f, 2.0f);
        {
            vu0_q offset = func_L00_005EEBD0(0.0f, D_L01_00221154);

            place = vu0_add_xyz(muzzle, offset);
        }
        size = func_00472EB8(D_L01_00221170, D_L01_00221174) * 210000.0f;
        place = vu0_sub_xyz(place, velocity);
        func_00493A18(&place, &velocity, life, D_L01_00221158, D_L01_0022115C, spin, size, D_L01_00221178, D_L01_00221164, 0.0f, 0.0f);
        if (fabs_asm(angle) > 1e-5f) {
            spray = vu0_spin(axis, spin_quat(vu0_axis_quat(hero->aim, -angle * 0.5f)));
        }
    }
}
