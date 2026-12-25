/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} Table;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} Kind;

typedef struct {
    u8 pad0[0x50];
    Kind *f50;
    u8 pad54[0x41C];
} Slot;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x1E0];
    vu0_q f200;
    u8 pad210[0x180];
    vu0_q f390;
} View;

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
} Owner;

typedef struct {
    vu0_q muzzle;
    vu0_q shot_vector;
    vu0_q aim_point;
    vu0_q target_point;
    u8 pad40[0x8];
    Owner *f48;
    s32 target_uid;
    u8 pad50[0x10];
    Moby *target;
    View *f64;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0[3];
};

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Shape;

typedef struct {
    u8 pad0[0x120];
    vu0_q f120;
} Motion;

struct Hero {
    u8 pad0[0x14];
    Table *f14;
    u8 pad18[0x8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q fA0;
    u8 padB0[0x510];
    vu0_q f5C0;
    u8 pad5D0[0x142C];
    Moby *f19FC;
    u8 pad1A00[0x10];
    vu0_q f1A10;
    f32 f1A20;
    u8 pad1A24[0x5C];
    vu0_q f1A80;
    u8 pad1A90[0x50];
    s32 f1AE0;
    u8 pad1AE4[0x24];
    f32 f1B08;
    s32 f1B0C;
    u8 pad1B10[0xABC];
    s32 f25CC;
    u8 pad25D0[0x4];
    s32 f25D4;
    u8 pad25D8[0x88];
    u8 f2660;
    u8 pad2661[0xC];
    u8 f266D;
    u8 pad266E[0x682];
    vu0_q f2CF0;
    u8 pad2D00[0x120];
    f32 f2E20;
    u8 pad2E24[0xD8];
    View *f2EFC;
};

extern s32 D_0021EE54;
extern s32 D_002204B0;
extern Slot cameras[];

extern s32 func_00454480(s32, s32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern Motion *func_00476ED0(Moby *);
extern Shape *func_00476F70(Moby *);
extern s32 func_00512370(Moby *);
extern s32 func_00526388(Hero *);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_L01_005DC118(s32);
extern void func_L01_0053C428(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 hud_pulse_color(f32 *, s32 *, s32, f32);
extern Moby *func_L01_00693958(Hero *, Vars *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);
extern Moby *func_L01_00693BB0(Hero *, Vars *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square of a vector's length. */
static __inline__ f32 length_squared(vu0_q v) {
    return dot(v, v);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Whether a point is nearer to the camera than the hero is. */
static __inline__ s32 is_nearer(vu0_q point, Hero *hero) {
    s32 r = length_squared(vu0_sub_xyz(point, hero->f2EFC->f0)) < length_squared(vu0_sub_xyz(hero->fA0, hero->f2EFC->f0));

    return r;
}

/* Whether a point lies between the camera and the hero, so that it is no target. */
static __inline__ s64 is_before(vu0_q point, Hero *hero) {
    s32 r = is_nearer(point, hero);

    return r;
}

static __inline__ s32 number_of(Hero *hero) {
    return hero->f14->f4C(hero);
}

static __inline__ s32 kind_in(Slot *slots, Hero *hero) {
    return slots[number_of(hero)].f50->f86;
}

/* Shows the gun's beam in a colour, on the machine whose player holds it. */
static __inline__ void show_beam(Hero *hero, Moby *moby, s32 color, vu0_q *end, s32 kind, f32 size) {
    if (hero->f266D != 0) {
        func_L01_0053C428(number_of(hero), moby, color, size, end, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Whether the hero is about to fire. */
#define IS_FIRING(hero) ((hero)->f2E20 > 0.0f && (hero)->f25CC != 0x17 && (hero)->f25CC != 0x18 && (hero)->f25CC != 0x19 && (hero)->f25CC != 0x1A)

/* Aims the hero's gun: where the shot goes, the target it is drawn to and the beam that shows it. */
void hero_gun_aim_update(Moby *moby, Hero *hero) {
    Moby *target = 0;
    Vars *vars = moby->vars;
    s32 mod_count;
    f32 lock_threshold;

    vars->shot_vector = vu0_scale_xyz(unit_of(moby->fC0[1]), vu0_const_x(0xBF800000));
    mod_count = alpha_mod_installed_count(vars->f48->f26E4, 2, 3);
    lock_threshold = 0.92f - mod_count * 0.046f;
    if (D_0021EE54 == 1) {
        lock_threshold = 0.9f - mod_count * 0.0449999981f;
    }
    if (hero->f1AE0 != 0 && hero->f266D != 0) {
        vu0_q from = vars->muzzle;
        vu0_q aim = hero->f1A80;
        vu0_q spread;

        if ((u8)is_nearer(aim, hero)) {
            aim = vu0_add_xyz(hero->f2EFC->f0, vu0_scale_xyz(hero->f2EFC->f390, vu0_const_x(0x41F00000)));
        }
        aim = vu0_add_xyz(aim, vu0_scale_xyz(vu0_sub_xyz(vars->f64->f10, moby->position), vu0_const_x(0xBEB33333)));
        func_00473078(&spread, 0.0f, 0.3f);
        vars->aim_point = vu0_add_xyz(aim, spread);
        vars->shot_vector = vu0_sub_xyz(vars->aim_point, from);
        if (IS_FIRING(hero) && kind_in(cameras, hero) != 0x17 && kind_in(cameras, hero) != 0x13 && kind_in(cameras, hero) != 0x14 && (hero->f266D == 0 || func_L01_005DC118(number_of(hero)) == 0)) {
            if (hero->f1A20 > lock_threshold && (D_0021EE54 == 1 || mod_count > 0)) {
                s32 ahead;

                target = hero->f19FC;
                ahead = dot(vu0_sub_xyz(target->position, hero->fA0), hero->f20) >= 0.0f;
                show_beam(hero, moby, hud_pulse_color(&hero->f1B08, &hero->f1B0C, ahead, 150.0f), 0, 0x56, 0.7f);
            } else {
                show_beam(hero, moby, hud_pulse_color(&hero->f1B08, &hero->f1B0C, 0, 150.0f), 0, 0x56, 0.7f);
                if (dot(vars->shot_vector, moby->fC0[1]) > 0.0f) {
                    vars->shot_vector = vu0_resize_copy(hero->f2EFC->f200, 20.0f);
                } else {
                    vars->shot_vector = vu0_resize_copy(vars->shot_vector, 20.0f);
                }
            }
        }
    } else {
        vars->shot_vector = vu0_resize_copy(hero->f5C0, 20.0f);
        if (hero->f25D4 == 0xF) {
            if (dot(vars->shot_vector, hero->f2CF0) <= 0.4f) {
                vars->shot_vector = vu0_scale_xyz(hero->f2CF0, vu0_const_x(0x41A00000));
            }
        }
        if (D_0021EE54 == 1) {
            target = func_L01_00693958(hero, vars, &vars->shot_vector, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.610865235f, 0, 0);
        } else {
            target = func_L01_00693BB0(hero, vars, &vars->shot_vector, 0.5235988f, 1.0471976f, 40.0f, 0.31415927f, 0.31415927f, 0, 0);
        }
    }
    if (hero->f2660 != 0) {
        vars->shot_vector = vu0_resize_copy(moby->fC0[1], -20.0f);
        target = 0;
    }
    if (target != 0 && (target->f34 & 0x1000)) {
        Shape *shape;
        Motion *motion;
        s64 before;

        vars->target_point = target->position;
        shape = func_00476F70(target);
        if (shape != 0) {
            vars->target_point = vu0_add_xyz(vars->target_point, vu0_scale_xyz(target->fC0[2], vu0_load_x(shape->f14)));
        }
        motion = func_00476ED0(target);
        before = is_before(vars->target_point, hero);
        if (!before && IS_FIRING(hero) && (hero->f266D == 0 || func_L01_005DC118(number_of(hero)) == 0)) {
            f32 share = (hero->f1A20 - lock_threshold) / (1.0f - lock_threshold);
            s32 color;
            s32 visible;
            vu0_q lead;

            share = share < 1.0f ? share : 1.0f;
            share = share > 0.0f ? share : 0.0f;
            if (func_00526388(hero)) {
                color = func_00454480(0xFF0FFFFF, 0xFF0F0FFF, share);
            } else {
                color = 0xFF0F0FFF;
            }
            visible = 1;
            if (hero->f1AE0 == 0) {
                if (dot(hero->f2CF0, unit_of(vu0_sub_xyz(vars->target_point, moby->position))) < 0.0f) {
                    visible = 0;
                }
            }
            if (visible && (D_0021EE54 == 1 || mod_count > 0)) {
                f32 size = fabs_asm(0.9f - ratio(distance(hero->f2EFC->f0, vars->target_point), 150.0f) * 0.65f);

                show_beam(hero, moby, color, &vars->target_point, 0x26, size);
            }
            lead = vu0_zero_r();
            if (shape != 0) {
                lead = hero->f1A10;
            }
            if (hero->f1AE0 == 0 && motion != 0 && length_squared(motion->f120) > 0.0f) {
                lead = motion->f120;
            }
            {
                f32 part = 0.8f;
                f32 k = ratio(distance(vars->muzzle, vars->target_point), 1.4000001f) * part;

                vars->target_point = vu0_add_xyz(vars->target_point, scaled(lead, k));
            }
        }
        if (!before) {
            vars->shot_vector = vu0_resize_copy(vu0_sub_xyz(vars->target_point, vars->muzzle), 20.0f);
            vars->target_uid = func_00512370(target);
            vars->target = target;
            return;
        }
    }
    vars->target_uid = D_002204B0;
    vars->target = 0;
}
