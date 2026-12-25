/* cflags: -fno-cse-skip-blocks -fno-thread-jumps -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Hero *);
} HeroCalls;

struct Hero {
    u8 pad0000[0x14];
    HeroCalls *f14;
    u8 pad0018[0x25CC - 0x18];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x2E20 - 0x266E];
    f32 f2E20;
    u8 pad2E24[0x2ED6 - 0x2E24];
    u8 f2ED6;
    u8 pad2ED7[0x2F14 - 0x2ED7];
    s32 f2F14;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 f2F24;
};

typedef struct {
    u8 pad00[0x23];
    u8 f23;
    u8 pad24[0xC0 - 0x24];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad00[0x32];
    s8 f32;
    u8 pad33;
    s8 f34;
} Rules;

s32 is_multiplayer = 0;
extern Rules *match_rules;
extern s32 current_view;
extern vu0_q camera_basis[];
extern s32 D_00222268[2];

extern Hero *func_005112C8(Moby *);
extern s32 func_00525190(Hero *);
extern void func_L00_005F1778(Moby *, vu0_q *, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 lerp_float(f32, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_angle(void);
extern void func_00450970(void *, vu0_q *, s32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_L00_005B7820(void *, vu0_q *, s32, s32, s32, s32, f32);

/* A part of a whole. */
static __inline__ f32 part_of(s32 n, f32 whole) {
    return (f32)n / whole;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q r[1];

    r[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(r[0]);
}

/* A row of a matrix. */
static __inline__ vu0_q *row(vu0_q *m, s32 i) {
    return m + i;
}

/* Gives a vector a length. */
static __inline__ void resize(vu0_q *out, vu0_q *v, f32 length) {
    *out = vu0_resize_copy(*v, length);
}

/* A vector made one long. */
static __inline__ void unit(vu0_q *out, vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    *out = r;
}

/* Draws the beam of a weapon from the camera's place to its end: a flat strip that is as wide as the weapon is loaded. */
void func_L00_006B0B98(Moby *moby) {
    Hero *hero = func_005112C8(moby);
    vu0_q m[4];
    vu0_q end;
    f32 charge, facing;
    s32 color, own;
    u32 axes;
    vu0_q *first, *rows;

    if (hero == 0) {
        return;
    }
    if (is_multiplayer != 1 || match_rules->f32 == 0 || hero->f2F14 != 1 || hero->f2ED6 != 0) {
        return;
    }
    if ((hero->f266D == 0 || current_view == hero->f14->f4C(hero)) && hero->f266D != 0 && hero->f25CC == 0x1D) {
        return;
    }
    if (hero->f266D == 0) {
        return;
    }
    if (current_view == hero->f14->f4C(hero) && func_00525190(hero) == 2) {
        return;
    }
    /* FAKEMATCH: own is always 1 and its test below leaves no code. The label of the flat arm then has two uses while cse1 runs, so cse1 does
     * not carry the address of m into that arm: the disc reads the row through $s4 there. Plain wordings of the test fold in cse1. */
    own = 1;
    charge = hero->f2E20 / hero->f2F24;
    charge = charge > 1.0f ? 1.0f : charge;
    charge = charge < 0.0f ? 0.0f : charge;
    axes = (u32)moby->axes;
    facing = fabs_asm(dot(camera_basis[0], *(vu0_q *)(axes + 0x20)));
    first = m;
    func_L00_005F1778(moby, &end, 0);
    {
        vu0_q look = camera_basis[2], eye = camera_basis[-2];

        m[0] = vu0_sub_xyz(end, eye);
        m[2] = vector_lerp(*(vu0_q *)(axes + 0x20), look, facing);
    }
    {
        vu0_q way = m[0], back = way, side = first[2], weight, scale, r, sum, saved[2];
        s32 acc, word, state, nonzero;

        vu0_cross_onto_acc(way, side, acc);
        m[1] = way;
        weight = vu0_ones();
        word = vu0_word(-0.5f);
        scale = vu0_word_x(word);
        r = back;
        sum = vu0_sum_acc(vu0_mul(r, r), weight, acc);
        vu0_rsqrt_by(scale, sum, state);
        saved[0] = sum;
        nonzero = vu0_low_word(sum);
        if (nonzero) {
            r = vu0_times_q_last(back, state);
        } else {
            vu0_clear_done(r, state);
        }
        *first = r;
    }
    rows = m;
    {
        vu0_q way = m[0];

        m[3] = vu0_add_xyz(end, way);
    }
    if (hero->f266D == 0 || (own != 0 && current_view != hero->f14->f4C(hero))) {
        s32 dark;
        f32 scale;

        unit(row(m, 1), &rows[1]);
        resize(row(m, 2), &rows[2], lerp_float(1.25f, 1.0f, facing));
        color = color_mix(0x4060C0C0, 0x406060FF, charge);
        dark = (color & 0xFF000000) | 0x808080;
        scale = -0.3f;
        if (match_rules->f34 != 0) {
            facing = part_of(moby->f23, 102.4f);
            facing = facing > 1.0f ? 1.0f : facing;
            facing = facing < 0.1f ? 0.1f : facing;

            scale = lerp_float(0.0f, scale, facing);
            color = color_mix(dark, color, facing);
        }
        func_00450970(D_00222268, m, 0x20, scale, rand_angle(), dark, color, 0x80808080, 0x80808080, 0x4D, -1);
    } else {
        vu0_q flat[4];
        vu0_q *strip;

        resize(row(m, 1), &rows[1], 0.75f);
        resize(row(m, 2), &rows[2], lerp_float(0.8f, 0.75f, facing));
        strip = flat;
        {
            vu0_q c = m[0], b = rows[2], a = rows[1], d = rows[3];

            flat[2] = c;
            flat[1] = b;
            flat[3] = d;
            flat[0] = a;
        }
        color = color_mix(0x20105050, 0x20101080, charge);
        if (match_rules->f34 != 0) {
            facing = part_of(moby->f23, 102.4f);
            facing = facing > 1.0f ? 1.0f : facing;
            facing = facing < 0.1f ? 0.1f : facing;

            color = color_mix(color & 0xFFFFFF, color, facing);
        }
        func_L00_005B7820(D_00222268, strip, 0x16, color, 4, 0, 0.0f);
    }
}
