/* cflags: @divpad -mvu0-use-vf0-vf7 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    vu0_q fB0;
    u8 padC0[0x130 - 0xC0];
    vu0_q f130;
    vu0_q f140;
    vu0_q f150;
    vu0_q f160;
    vu0_q f170;
    vu0_q f180;
    vu0_q f190;
    u8 pad1A0[0x1B0 - 0x1A0];
    f32 f1B0;
    f32 f1B4;
    f32 f1B8;
    f32 f1BC;
    f32 f1C0;
    f32 f1C4;
    u8 pad1C8[0x204 - 0x1C8];
    f32 radius;
    u8 pad208[4];
    s32 f20C;
    u8 pad210[0x226 - 0x210];
    u8 f226;
    u8 pad227[0x240 - 0x227];
    f32 radius_squared;
    u8 pad244[0x2CC - 0x244];
    f32 f2CC;
    u8 pad2D0[0x3A0 - 0x2D0];
    s16 f3A0;
    u8 pad3A2[0x1DD8 - 0x3A2];
    s32 f1DD8;
    u8 pad1DDC[0x1E60 - 0x1DDC];
    vu0_q f1E60;
    u8 pad1E70[0x25C4 - 0x1E70];
    f32 f25C4;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x2FCB - 0x25D8];
    u8 f2FCB;
} Hero;

typedef struct {
    f32 v;
} Rate;

extern s32 is_multiplayer;
extern Rate seconds_per_frame;

extern void func_0051C940(Hero *, s32);
extern f32 hero_dot_facing(Hero *, vu0_q);
extern void func_00524838(Hero *, vu0_q *, vu0_q *);
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern f32 func_00524B88(Hero *, vu0_q *);
extern void func_00524BF0(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_settle_on_ground(Hero *);
extern void func_L00_006C2808(Hero *);
extern void func_L00_006CE4D8(Hero *, s32, vu0_q *, vu0_q *);

/* The squared length of a vector. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector, in the x lane. */
static __inline__ vu0_q length_x(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    return vu0_sqrt_into(sum, saved, sum);
}

/* The root of a sum of squares, in the register of the vector. */
static __inline__ vu0_q root_of(vu0_q sum, vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt_into(sum, saved, v);
}

/* Whether a vector is longer than a limit on the ground. */
static __inline__ s32 is_longer_xy(Hero *hero, vu0_q v) {
    vu0_q saved[2];
    f32 length = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));

    return length > hero->radius - 0.02f;
}

/* Whether a vector is longer than a limit; the limit is squared. */
static __inline__ s32 is_longer(vu0_q v, f32 limit) {
    return limit < length_squared(v);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* A vector at a length of 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The highest speed in a frame of a length. */
static __inline__ f32 top_speed(f32 rate) {
    return rate * 52.0f;
}

/* A number that is not below 0. */
static __inline__ f32 positive(f32 x) {
    return x < 0.0f ? 0.0f : x;
}

/* A number between two limits. */
static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    x = x < low ? low : x;
    return x > high ? high : x;
}

/* (1, 1, 1, 1), made at the place that uses it. */
#define fresh_ones() __extension__({                              \
        vu0_q ones_;                                              \
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones_));      \
        ones_;                                                    \
    })

/* Moves the hero by its speed: keeps the speed within its limits, tests the place against the world and works out how far it
 * really came. */
void func_L00_006C28D8(Hero *hero) {
    vu0_q before = hero->position;
    f32 limit = hero->radius - 0.02f;
    f32 limit_squared = hero->radius_squared - 0.0004f;
    s32 pushed;
    vu0_q step;
    vu0_q place;
    f32 part;

    if (is_multiplayer != 1) {
        func_L00_006CE4D8(hero, hero->f1DD8, &hero->f140, &hero->fB0);
    }
    if (hero->f25CC == 0x14 || hero->f25CC == 0x83) {
        f32 up;

        if (hero->f3A0 == 0) {
            if (limit < hero_get_ground_speed(hero, &hero->f130)) {
                hero_set_ground_length(hero, &hero->f130, &hero->f130, limit);
            }
        }
        up = func_00524B88(hero, &hero->f130);
        if (up < 0.0f) {
            f32 most = -hero->f2CC;

            if (up < most) {
                func_00524BF0(hero, &hero->f130, &hero->f130, clamped(up, most - 0.1f, 0.0f));
            }
        }
        if (hero->f25CC == 0x14) {
            f32 length = vu0_read_x(length_x(hero->f130));

            if (limit < length) {
                hero->f130 = vu0_scale_xyz(hero->f130, vu0_float_x(limit / length));
            }
        }
    } else if (hero->f25D4 == 0xF) {
        if (hero->f3A0 == 0) {
            if ((u8)is_longer_xy(hero, hero->f130)) {
                hero->f130 = vu0_resize_xy(&hero->f130, hero->radius - 0.02f);
            }
        }
    } else if (hero->f25D4 != 0xD) {
        if (hero->f25D4 != 0xE) {
            if (hero->f3A0 == 0) {
                if ((u8)is_longer(hero->f130, limit_squared)) {
                    hero->f130 = vu0_resize_at(&hero->f130, limit);
                }
            }
        }
    }
    hero->position = vu0_add_xyz(hero->position, hero->f130);
    if (hero->f2FCB) {
        hero->position = vu0_add_xyz(hero->position, hero->f1E60);
        qzero_r(&hero->f1E60);
        hero->f2FCB = 0;
    }
    hero->f226 = 0;
    hero->f20C = 0;
    pushed = 0;
    if (length_squared(hero->f140) > 1e-8f) {
        pushed = 1;
    }
    if (!pushed) {
        func_L00_006C2808(hero);
        func_0051C940(hero, 0);
        step = vu0_sub_xyz(hero->position, before);
        hero->f150 = step;
        hero_settle_on_ground(hero);
    } else {
        func_0051C940(hero, 0);
    }
    hero->f160 = vu0_sub_xyz(hero->position, before);
    hero->f180 = hero->f160;
    hero->f170 = hero->f160;
    hero->f160 = unit(hero->f160);
    part = dot(hero->f160, hero->f130);
    part = positive(part);
    hero->f160 = vu0_resize_by(&hero->f130, part, fresh_ones());
    {
        vu0_q way = hero->f130;

        func_00524838(hero, &way, &way);
        func_00524838(hero, &hero->f180, &hero->f180);
        hero->f180 = unit(hero->f180);
        {
            vu0_q goal = way;

            part = dot(hero->f180, goal);
            part = positive(part);
            hero->f180 = vu0_resize_by(&goal, part, fresh_ones());
        }
    }
    {
        vu0_q way = hero->f130;

        hero_set_ground_length(hero, &way, &way, 0.0f);
        hero_set_ground_length(hero, &hero->f170, &hero->f170, 0.0f);
        hero->f170 = unit(hero->f170);
        {
            vu0_q goal = way;

            part = dot(hero->f170, goal);
            part = positive(part);
            hero->f170 = vu0_resize_by(&goal, part, fresh_ones());
        }
    }
    vu0_store_x(&hero->f1B0, length_x(hero->f160));
    hero->f1B4 = hero_get_ground_speed(hero, &hero->f160);
    hero->f1B8 = hero_dot_facing(hero, hero->f160);
    hero->f1C0 = func_00524B88(hero, &hero->f160);
    hero->f1B8 = positive(hero->f1B8);
    place = hero->position;
    if (pushed) {
        vu0_q push = hero->f140;
        f32 w = vec_w(push);

        hero->position = vu0_add_xyz(place, push);
        push = vu0_from_quad(vu0_zero_r());
        hero->f140 = push;
        hero->f140 = vu0_set_w(push, vu0_w_float(w));
        func_L00_006C2808(hero);
        func_0051C940(hero, 0);
        hero->f150 = vu0_sub_xyz(hero->position, before);
        hero_settle_on_ground(hero);
        {
            vu0_q moved = vu0_sub_xyz(hero->position, place);
            s32 acc;

            hero->f190 = moved;
            step = vu0_mul(moved, moved);
            step = vu0_sum_acc(step, vu0_ones(), acc);
            vu0_store_x(&hero->f1C4, root_of(step, moved));
        }
        hero->f190 = vu0_set_w(hero->f190, hero->f140);
        hero->f140 = vu0_set_w(hero->f140, vu0_w_bits(0));
    } else {
        hero->f1C4 = 0.0f;
        qzero_r(&hero->f190);
    }
    hero->f150 = vu0_sub_xyz(hero->position, before);
    hero->f1BC = 0.0f;
    if (hero->f1B4 > 0.004f) {
        f32 slope = vec_z(hero->f150) / hero->f1B4;

        slope = slope > 0.5f ? 0.5f : slope;
        slope = slope < -0.5f ? -0.5f : slope;
        hero->f1BC = slope;
    }
    if (hero->f1B0 > top_speed(seconds_per_frame.v) * hero->f25C4) {
        hero->f150 = vu0_scale_xyz(hero->f150, vu0_float_x(top_speed(seconds_per_frame.v) * hero->f25C4 / hero->f1B0));
        hero->f1B0 = top_speed(seconds_per_frame.v) * hero->f25C4;
    }
}
