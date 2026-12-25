/* Not matching yet: SIZE ours 1488 / disc 1528 (tools/try_func.py func_L00_006B0B98 --diff). Not part of the build. */
/* cflags: -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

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

s32 D_0021E6B4 = 0;
extern Rules *D_0021DFF0;
extern s32 D_0021DD9C;
extern vu0_q D_0022C9E0[];
extern s32 D_00222268[2];

extern Hero *func_005112C8(Moby *);
extern s32 func_00525190(Hero *);
extern void func_L00_005F1778(Moby *, vu0_q *, s32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_004756D0(f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00472690(void);
extern void func_00450970(void *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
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

/* Gives a vector a length. */
static __inline__ void resize(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void make_unit(vu0_q *v) { *v = unit_of(*v); }
static __inline__ void set_side(vu0_q *m) { m[1] = vu0_cross_xyz(m[0], m[2], m[0]); }
static __inline__ void set_rows(vu0_q *m, vu0_q way, vu0_q up, f32 facing) { m[0] = way; m[2] = func_004756E0(up, D_0022C9E0[2], facing); m[1] = vu0_cross_xyz(m[0], m[2], m[0]); }
/* Draws the beam of a weapon from the camera's place to its end: a flat strip that is as wide as the weapon is loaded. */
void func_L00_006B0B98(Moby *moby) {
    Hero *hero = func_005112C8(moby);
    vu0_q m[4];
    vu0_q end;
    vu0_q *rows;
    f32 charge, facing, part;
    s32 color;

    if (hero == 0) {
        return;
    }
    if (D_0021E6B4 != 1 || D_0021DFF0->f32 == 0 || hero->f2F14 != 1 || hero->f2ED6 != 0) {
        return;
    }
    if (hero->f266D != 0 && D_0021DD9C == hero->f14->f4C(hero) && hero->f266D != 0 && hero->f25CC == 0x1D) {
        return;
    }
    if (hero->f266D == 0) {
        return;
    }
    if (D_0021DD9C == hero->f14->f4C(hero) && func_00525190(hero) == 2) {
        return;
    }
    charge = hero->f2E20 / hero->f2F24;
    charge = charge > 1.0f ? 1.0f : charge;
    charge = charge < 0.0f ? 0.0f : charge;
    facing = fabs_asm(dot(D_0022C9E0[0], moby->axes[2]));
    func_L00_005F1778(moby, &end, 0);
    set_rows(m, vu0_sub_xyz(end, D_0022C9E0[-2]), moby->axes[2], facing);
    
    m[0] = vu0_resize_at(&m[0], -0.5f);
    rows = m;
    m[3] = vu0_add_xyz(end, m[0]);
    if (hero->f266D == 0 || D_0021DD9C != hero->f14->f4C(hero)) {
        s32 dark;
        f32 scale;

        rows[1] = unit_of(rows[1]);
        rows[2] = vu0_resize_at(&rows[2], func_004756D0(1.25f, 1.0f, facing));
        color = func_00453C68(0x4060C0C0, 0x406060FF, charge);
        dark = (color & 0xFF000000) | 0x808080;
        scale = -0.3f;
        if (D_0021DFF0->f34 != 0) {
            part = part_of(moby->f23, 102.4f);
            part = part > 1.0f ? 1.0f : part;
            part = part < 0.1f ? 0.1f : part;

            scale = func_004756D0(0.0f, scale, part);
            color = func_00453C68(dark, color, part);
        }
        func_00450970(D_00222268, rows, 0x20, dark, color, 0x80808080, 0x80808080, 0x4D, scale, func_00472690(), -1);
    } else {
        vu0_q flat[4];

        rows[1] = vu0_resize_at(&rows[1], 0.75f);
        rows[2] = vu0_resize_at(&rows[2], func_004756D0(0.8f, 0.75f, facing));
        flat[0] = rows[1];
        flat[1] = rows[2];
        flat[2] = rows[0];
        flat[3] = rows[3];
        color = func_00453C68(0x20105050, 0x20101080, charge);
        if (D_0021DFF0->f34 != 0) {
            part = part_of(moby->f23, 102.4f);
            part = part > 1.0f ? 1.0f : part;
            part = part < 0.1f ? 0.1f : part;

            color = func_00453C68(color & 0xFFFFFF, color, part);
        }
        func_L00_005B7820(D_00222268, flat, 0x16, color, 4, 0, 0.0f);
    }
}
