/* cflags: @divpad -ffast-math -fno-rerun-loop-opt -mvu0-use-vf0-vf7 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L02_004C7740 nonmatching/pal/shared/func_L02_004C7740.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 health;
    s32 most;
    u8 pad8[0x10];
    s32 f18;
    u8 pad1C[8];
    s16 f24;
    u8 pad26[4];
    s16 f2A;
} Health;

typedef struct {
    u8 pad0[0x40];
    u8 pad40[5];
    u8 f45;
    u8 kind;
    u8 f47;
    u64 f48;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 fBC;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} ClassData;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x58];
    void *driver;
    u8 pad2BC[0x1C];
    s32 f2D8;
    u8 pad2DC[0x338 - 0x2DC];
    f32 f338;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x202 - 0x174];
    u8 f202;
} Vars;

typedef struct {
    u8 pad0[0x14];
    f32 slow;
    f32 fast;
} Settings;

extern vu0_q D_L02_003A5E50[];
f32 D_L02_002221E4 = 1.25f;
f32 D_L02_002221E8 = 1.1f;
vu0_q *D_L02_002221EC = D_L02_003A5E50;
extern f32 D_L02_003A5ED0[];
extern Settings D_L02_003A5F90;
extern Moby *D_00239858[];
extern vu0_q D_00239860;
extern vu0_q D_00239870;
extern s32 D_0021EE54;
extern u8 D_0021DEBE;

extern s32 func_00444D38(vu0_q *, void *, f32);
extern void *func_004426C8(vu0_q *, s32, Moby *, f32);
extern s32 func_00445AB0(void);
extern void func_00519010(void *);
extern void func_0053E0A0(Vehicle *, u32, u16, s32);
extern s32 func_00478000(Moby *);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern s32 func_L01_00595A80(Moby *);
extern Health *func_00476F70(Moby *);
extern void func_L00_005EAF80(Moby *, Moby *, s32, vu0_q, f32);
extern s32 func_00511D80(Moby *);
extern s32 func_00475F88(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_L01_005D3C20(vu0_q *, vu0_q *, s32, f32, u32, f32, f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_L02_004C74E8(s32);
extern s32 func_L02_004C7538(s32);
extern s32 func_L02_004C7578(s32);
extern s32 func_L02_004C75E0(vu0_q, vu0_q);

/* A vector of three floats. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(saved[1]);
}

/* The length of a vector on the ground plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(saved[1]);
}

/* The dot product of two vectors; acc is one variable of the function, as in vu0_sum_acc. */
#define dot(a, b, acc)                                           \
    __extension__({                                              \
        vu0_q saved_[1];                                         \
        saved_[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc); \
        vu0_read_x(saved_[0]);                                   \
    })

/* Moves a point back by a vector. */
static __inline__ void move_back(vu0_q *point, vu0_q by) {
    *point = vu0_sub_xyz(*point, by);
}

static __inline__ f32 at_most(f32 v, f32 high) {
    return v > high ? high : v;
}

static __inline__ f32 at_least(f32 v, f32 low) {
    return v < low ? low : v;
}

/* A constant divisor: written in place, -ffast-math turns it into a product. */
static __inline__ f32 ratio(f32 value, f32 whole) {
    return value / whole;
}

/* Whether a push off the ground is faster than it was. */
static __inline__ u8 lifted(vu0_q normal, f32 bounce) {
    struct {
        u8 on;
    } result;

    result.on = vec_z(normal) > -0.6f && bounce > 1.01f;
    return result.on;
}

/* Tests the eight corners of a vehicle against what is round it. */
s32 func_L02_004C7740(Moby *moby, Vars *vars) {
    vu0_q point;
    Vehicle *vehicle = vars->vehicle;
    s32 acc;
    vu0_q away;
    s32 pass, i, hit, kind;
    s32 result = 0;
    s32 once = 0;

    moby->f98 = 0;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 8; i++) {
            point = vu0_turn_point(D_L02_002221EC[i], moby->basis, moby->position);
            if (pass == 1 && func_L02_004C75E0(moby->position, point)) {
                away = vu0_sub_xyz(point, D_00239860);
                away = vu0_scale_xyz(away, vu0_const_x(0x3F8CCCCD));
                move_back(&moby->position, away);
                point = vu0_turn_point(D_L02_002221EC[i], moby->basis, moby->position);
            }
            if (func_00444D38(&point, 0, D_L02_003A5ED0[i])) {
                hit = 1;
                kind = 0xC;
            } else {
                hit = func_004426C8(&point, 4, moby, D_L02_003A5ED0[i]) != 0;
                kind = func_00445AB0();
            }
            if (hit) {
                f32 bounce, speed;
                s32 slide, off;
                vu0_q aim, normal;
                f32 low, high, drop;

                if (pass == 0) {
                    break;
                }
                bounce = D_L02_002221E4;
                speed = length_of(vehicle->velocity);
                slide = func_L02_004C74E8(kind);
                if (slide) {
                    bounce = 1.01f;
                }
                if (func_L02_004C7538(kind)) {
                    bounce = 0.75f;
                    if (!once) {
                        s32 dead;

                        once = 1;
                        if (vehicle->f2D8 & 4) {
                            dead = 1;
                        } else {
                            dead = 0;
                        }
                        if (vehicle->driver) {
                            func_00519010(vehicle->driver);
                        }
                        vars->f202 = once;
                        if (dead) {
                            func_0053E0A0(vehicle, 0xFFFFFFFF, 0xD, -1);
                        }
                    }
                } else {
                    Moby *object = D_00239858[0];

                    if (object) {
                        s32 flags = 0x800;
                        f32 damage;
                        vu0_q push;
                        vu0_q *basis = moby->basis;

                        if (D_0021EE54 != 1 && D_0021DEBE) {
                            flags = 0xC00;
                        }
                        damage = (length_of(vehicle->velocity) - D_L02_003A5F90.slow) / (D_L02_003A5F90.fast - D_L02_003A5F90.slow);
                        damage = at_most(damage, 1.0f);
                        damage = at_least(damage, 0.0f);
                        damage = func_00475FB0(2.0f, 20.0f, damage) * vehicle->f338;
                        if (dot(vu0_sub_xyz(object->position, moby->position), basis[1], acc) > 0.0f) {
                            push = vu0_scale_xyz(basis[1], vu0_const_x(0x3DCCCCCD));
                        } else {
                            push = vu0_scale_xyz(basis[1], vu0_const_x(0xBDCCCCCD));
                        }
                        if (object->fBC == 0x24C8) {
                            func_00474E58(object, moby, 0x800, 999.0f, point, push);
                            bounce = 0.25f;
                        } else if (func_00478000(object)) {
                            if (speed >= D_L02_003A5F90.slow * 0.5f) {
                                func_00474E58(object, moby, 0x800, damage, point, push);
                                bounce = 0.25f;
                            }
                        } else if (func_L01_00595A80(object)) {
                            Health *health = func_00476F70(object);
                            f32 all;

                            if (health) {
                                health->f24 = 0;
                                health->f2A = 0;
                                health->f18 = 0;
                                all = health->most + 1.0f;
                            } else {
                                all = 9999.9f;
                            }
                            func_L00_005EAF80(object, moby, 0x800, D_00239860, all);
                        } else if (speed >= D_L02_003A5F90.slow) {
                            if (object && object->class && object->class->kind == 0x16) {
                                Health *health;

                                func_00474E58(object, moby, 0x800, damage, point, push);
                                health = func_00476F70(object);
                                if (health) {
                                    if (health->most <= damage) {
                                        bounce = 0.25f;
                                    } else if (health->health <= damage) {
                                        bounce = 0.75f;
                                    }
                                }
                            } else if (!func_00511D80(object) && object->class && object->class->kind == 5 && (object->class->f45 & 0x40)) {
                                Health *health;

                                func_00474E58(object, moby, flags, damage, point, push);
                                health = func_00476F70(object);
                                if (health) {
                                    if (health->most <= damage) {
                                        bounce = 0.25f;
                                    } else if (health->health <= damage) {
                                        bounce = 0.75f;
                                    }
                                }
                            }
                        }
                    }
                }
                result = 1;
                if (!func_L02_004C7538(kind)) {
                    moby->position = vu0_add_xyz(moby->position, vu0_sub_xyz(D_00239870, point));
                }
                aim = vu0_sub_xyz(D_00239860, point);
                vu0_normalize(&aim);
                normal = aim;
                if (vec_z(normal) > -0.6f) {
                    bounce = at_most(bounce, D_L02_002221E8);
                }
                off = 0;
                speed = dot(normal, vehicle->velocity, acc);
                /* FAKEMATCH: `off` is always 0 and the test leaves no code. The disc reads the ones of the dot product and of the
                 * resize below from two stack slots, so the first cse pass did not see both in one block: something stood here
                 * whose label went away later, such as a check that is switched off. What it was is not known. */
                if (off && speed < 0.0f) {
                    speed = 0.0f;
                }
                away = vu0_resize_at_acc(&normal, speed * bounce, &acc);
                if (lifted(normal, bounce)) {
                    away = vu0_scale_z(away, vu0_float_x(1.01f / bounce));
                }
                low = 0.20000002f;
                high = 0.3f;
                if (slide || vec_z(normal) > -0.6f) {
                    f32 z = vec_z(away);

                    away = vu0_resize_xy(&away, flat_length(away) * 1.5f);
                    low *= 0.5f;
                    high *= 0.5f;
                    away = vu0_set_z(away, vu0_float_x(z));
                }
                drop = vu0_lane_z(vehicle->velocity) - vec_z(away);
                if (drop > low) {
                    f32 t = (drop - low) / (high - low);

                    t = at_most(t, 1.0f);
                    away = vu0_add_z(away, vu0_float_x((drop - low) * func_00475FB0(0.0f, 0.15144481f, t)));
                }
                vehicle->velocity = vu0_sub_xyz(vehicle->velocity, away);
                if (speed > 0.120000005f && !slide && !func_L02_004C7578(kind)) {
                    s32 count, j;
                    vu0_q base;
                    vu0_q half;
                    f32 t = ratio(speed - 0.120000005f, 0.18f);

                    t = at_most(t, 1.0f);
                    t = at_least(t, 0.0f);
                    count = func_00475F88(10, 20, t);
                    half = vu0_const_x(0x3F000000);
                    base = vu0_scale_xyz(vehicle->velocity, half);
                    base = vu0_sub_xyz(base, vu0_scale_xyz(away, vu0_const_x(0x3C23D70A)));
                    base = vu0_sub_xyz(base, vu0_scale_xyz(normal, vu0_const_x(0x3CF5C290)));
                    base = vu0_add_z(base, vu0_const_x(0x3DB851EC));
                    for (j = 0; j < count; j++) {
                        vu0_q start, way, spread, step;
                        f32 x, y, z, along;

                        x = func_00472EB8(-0.060000002f, 0.060000002f);
                        y = func_00472EB8(-0.060000002f, 0.060000002f);
                        z = func_00472EB8(-0.060000002f, 0.060000002f);
                        spread = make(x, y, z);
                        if (dot(spread, normal, acc) > 0.0f) {
                            spread = vu0_neg_xyz(spread);
                        }
                        way = vu0_add_xyz(base, spread);
                        func_00473078(&start, 0.0f, 0.3f);
                        along = dot(start, normal, acc);
                        step = normal;
                        step = vu0_scale_xyz(step, vu0_float_x(along));
                        step = vu0_scale_xyz(step, vu0_lit_x(0.8f));
                        start = vu0_sub_xyz(start, step);
                        start = vu0_add_xyz(start, D_00239860);
                        func_L01_005D3C20(&start, &way, func_00472E70(0x19, 0x32), 0.0072000003f, 0x80003CFF, 0.0f, 2.0f, 0.98800004f);
                    }
                    func_004E2EF0(0, 0, moby);
                }
                if (moby->state == 3 || moby->state == 5) {
                    away = vu0_scale_lit(vehicle->velocity, 0.052982014f);
                    if (vec_z(away) < 0.0f) {
                        away = vu0_set_z(away, vu0_const_x(0));
                    }
                    vehicle->velocity = vu0_sub_xyz(vehicle->velocity, away);
                }
            }
        }
        if (!hit) {
            break;
        }
    }
    moby->f98 = ((ClassData *)moby->class)->f10;
    return result;
}
