/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    f32 fC;
    u8 pad10[4];
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
    s32 f1C;
    s16 f20;
    s16 f22;
    u8 pad24[8];
    f32 f2C;
    u8 pad30[0xC20];
    vu0_q fC50[12];
    f32 fD10[12];
    u8 padD40[4];
    f32 fD44;
    f32 fD48;
    f32 fD4C;
    vu0_q fD50;
    vu0_q fD60;
    s32 fD70;
    struct Moby *fD74;
    struct Moby *fD78;
    s32 fD7C;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x48];
    u8 f69;
    u16 f6A;
    u8 pad6C[0x40];
    Vars *fAC;
    u8 padB0[0x30];
    vu0_q fE0;
    u8 padF0[4];
    f32 fF4;
    f32 fF8;
} Moby;

typedef struct {
    u8 f0, f1, f2, f3;
    s32 f4;
} Particle;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Textures;

extern u8 D_00222A98[4];
extern u8 D_00222A9C[4];
extern vu0_q D_002301C0[];
extern Textures D_00298958;

extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern s32 func_00453508(s16 *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00472630(f32, f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00592F60(Moby *, vu0_q *, vu0_q *, s32, f32, f32, s32, s32, s32);
extern u8 *func_00494B40(vu0_q *, vu0_q *, s32, f32);
extern f32 func_004539F0(f32, f32);
extern void func_L01_00501E90(Moby *);
extern void func_L01_00502A58(Moby *);
extern void func_L01_00502B80(Moby *);

/* A vector scaled to length 1, by address. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
    vu0_normalize(out);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    unit_to(&r, &v);
    return r;
}

/* Scales a vector to a length. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* The cross product of a and b. */
static __inline__ void cross_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_cross_xyz(*b, *a, *b);
}

/* The direction (cos, sin, 0) of an angle. */
static __inline__ vu0_q heading(f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q way;

    vu0_sin_cos(angle, pair, vf15);
    way = vu0_set_xyz(way, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    return way;
}

/* The length of the xy part of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Starts a spark that flies off. */
static __inline__ u8 *spark(vu0_q *place, vu0_q *way, s32 color, s32 spin, s32 glow, f32 speed, f32 size, s32 kind) {
    return func_L00_00617B48(place, way, 0x14, color, spin, glow, glow, speed, size, 0.0f, kind);
}

/* The smaller of two numbers. */
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Turns z round where it is below the floor. */
static __inline__ void raise(vu0_q *v, f32 floor) {
    if (vec_z(*v) < floor) {
        *v = vu0_set_z(*v, vu0_float_x(-vec_z(*v)));
    }
}

/* The glow of a spark. */
static __inline__ void set_glow(u8 *part, u8 glow) {
    part[3] = glow;
}

/* vu0_clear as a macro. */
#define vu0_clear_here()                                      \
    __extension__({                                          \
        vu0_q none_;                                         \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(none_));   \
        none_;                                               \
    })

/* The quaternion of a turn about a unit axis; x has the sine and the cosine. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear_here(), *x);
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, &unit, &lanes);
}

/* v turned by quat. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_00502FD8(Moby *moby) __attribute__((register_precision(fp, 128)));

/* Update of the energy orb: sets up twelve beam directions, runs a timer for the lightning bolts, fires the beam at the
 * target and throws sparks. The first beam vector is read before it is set, as on the disc: only its w is left. */
void func_L01_00502FD8(Moby *moby) {
    vu0_q view, dir, place, aim;
    vu0_q flat, away;
    Vars *vars;
    s32 j, k, i, n;

    moby->f6A++;
    vars = moby->fAC;
    vars->f0 = func_00453B10(vars->f0, 0.029088823f);
    vars->f4 = func_00453B10(vars->f4, 0.08726647f);
    switch (moby->f20) {
    case 0:
        vars->fD50 = vars->fD78->fE0;
        away = vu0_sub_xyz(moby->f10, vars->fD78->fE0);
        away = vu0_resize_at(&away, -25.0f);
        vars->fD50 = vu0_add_xyz(away, vars->fD50);
        for (j = 0; j < 12; j++) {
            f32 angle;

            vars->fD10[j] = func_004725D8(0.014544412f, 0.043633234f);
            vars->f2C = 2.0f;
            flat = heading(moby->fF8);
            view = unit_of(vu0_sub_xyz(D_002301C0[0], moby->f10));
            cross_to(&vars->fC50[j], &view, &flat);
            set_length(&vars->fC50[j], vars->f2C);
            angle = func_00472690();
            {
                vu0_q *spot = &vars->fC50[j];

                turn_about(spot, *spot, view, angle);
            }
        }
        func_L01_00501E90(moby);
        vars->f20 = vars->f1C;
        moby->f20 = 2;
        vars->fC = 2.5f;
        vars->f18 = 1;
        vars->f1A = 1;
        break;
    case 2:
        if (func_00453508(&vars->f20)) {
            moby->f20 = 3;
            vars->f20 = vars->f14;
            func_L01_00501E90(moby);
        }
        break;
    case 3:
        if (func_00453508(&vars->f20)) {
            if (vars->f16 != 0) {
                moby->f20 = 2;
                vars->f20 = 5;
            } else {
                vars->f20 = 5;
            }
        } else if (vars->f22 == 0) {
            func_L01_00501E90(moby);
        }
        break;
    }
    switch (moby->f69) {
    case 0:
        if (moby->f6A > 3) {
            moby->f69 = 2;
            vars->fD60 = moby->f10;
            vars->fD50 = vars->fD78->fE0;
            away = vu0_sub_xyz(moby->f10, vars->fD78->fE0);
            {
                vu0_q level = vu0_set_z(away, vu0_const_x(0));

                level = vu0_resize_at(&level, 25.0f);
                away = level;
            }
            vars->fD50 = vu0_add_xyz(away, vars->fD50);
        }
        break;
    case 2:
        func_004493E8(D_00222A98, func_L01_00502B80, moby);
        vars->fD4C += 0.16666667f;
        vars->fD44 = 1.0f;
        vars->fD4C = MIN(vars->fD4C, 1.0f);
        vars->fD48 += 0.033333335f;
        vars->fD48 = MIN(vars->fD48, 1.0f);
        for (k = 0; k < 3; k++) {
            s32 spin;
            u8 *part;
            f32 speed;

            func_00472798(&dir, 0.0500000045f, 0.06666667f);
            raise(&dir, 0.0f);
            spin = func_00472630(2.0f, 3.0f);
            speed = func_004725D8(0.8f, 1.25f) * 210000.0f;
            part = spark(&vars->fD60, &dir, 0x7F7F10, spin, 0x7F, speed, 2100.0f, 6);
            if (part != 0) {
                part[2] = *D_00298958.fD4;
            }
            spin = func_00472630(2.0f, 3.0f);
            speed = func_004725D8(0.8f, 1.25f) * 210000.0f;
            part = spark(&vars->fD60, &dir, 0x307C30, spin, 0x30, speed * 1.25f, 4200.0f, 0);
            if (part != 0) {
                set_glow(part, 0x44);
                part[2] = *D_00298958.fD4;
            }
        }
        func_L01_00592F60(moby, &moby->f10, &vars->fD60, 1, vars->fD7C, 1.0f, 0, 1, 0);
        break;
    }
    for (i = 0; i >= 0; i--) {
        u8 *ray;

        func_00472798(&place, 0.025f, 0.15f);
        {
            vu0_q middle = moby->f10;

            place = vu0_add_xyz(place, middle);
            aim = vu0_sub_xyz(middle, place);
        }
        aim = vu0_resize_at(&aim, 0.004166667f);
        ray = func_00494B40(&place, &aim, 0xF, 1.0f);
        if (ray != 0) {
            *(u32 *)(ray + 4) = 0xFFFF2020;
        }
    }
    for (n = 0; n >= 0; n--) {
        u8 *ray;

        func_00472798(&place, 0.025f, 0.15f);
        {
            vu0_q middle = moby->f10;

            place = vu0_add_xyz(place, middle);
            aim = vu0_sub_xyz(middle, place);
        }
        aim = vu0_resize_at(&aim, 0.004166667f);
        ray = func_00494B40(&place, &aim, 0xF, 0.75f);
        if (ray != 0) {
            *(u32 *)(ray + 4) = 0x7FFFFFFF;
        }
    }
    func_004493E8(D_00222A9C, func_L01_00502A58, moby);
    if (vars->fD74 != 0) {
        vu0_q gap = vu0_sub_xyz(vars->fD50, moby->f10);

        vars->fD74->fF4 = -func_004539F0(length_xy(gap), vec_z(gap));
        vars->fD74->fF8 = func_004539F0(vec_x(gap), vec_y(gap));
    }
}
