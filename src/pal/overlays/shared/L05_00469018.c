/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *f2EFC;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Model;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Model *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xB2 - 0x9C];
    s16 fB2;
} Moby;

typedef struct {
    u8 pad0[0x230];
    Moby *f230[12];
} Vars;

extern vu0_q D_L05_00221860;
vu0_q *D_L05_00221870 = &D_L05_00221860;
extern s32 D_0021DE40;
extern s32 D_0021E714;
extern vu0_q D_00239860[];
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 func_00454328(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L00_005F4188(Moby *, vu0_q *, s32);
extern void func_L01_0053C428(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    saved[1] = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved);
    return vu0_read_x(saved[1]);
}

/* The vector at an address. */
static __inline__ vu0_q by_address(const vu0_q *v) {
    return *v;
}

/* Where a gun looks from while it locks on, and while it aims. func_L01_004EDD38 has two functions in their place. */
static __inline__ vu0_q lock_point(Moby *moby) {
    return moby->f10;
}

static __inline__ vu0_q aim_point(Moby *moby) {
    return moby->f10;
}

/* Draws a gun's mark at a point when the hero's marks are on. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 fade, vu0_q *at, s32 kind, f32 spin) {
    if (hero->f266D != 0) {
        func_L01_0053C428(hero->f14->f4C(hero), moby, color, fade, at, kind, -1, 4, spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/*
 * Marks the targets a gun has locked on, once each and larger for more locks,
 * then the point its line of fire hits and the target it would take next.
 */
vu0_q func_L05_00469018(Moby *moby, Vars *vars, Hero *hero, vu0_q aim, f32 *reach, Moby *next, s32 locked) {
    Moby *targets[12];
    s32 locks[12];
    vu0_q at;
    vu0_q from;
    vu0_q result;
    s32 slots;
    s32 found;
    s32 count;
    s32 color;
    s32 i;
    s32 j;
    f32 far;
    f32 spin;
    f32 level;

    if (locked != 0) {
        from = lock_point(moby);
    } else {
        from = aim_point(moby);
    }
    at = moby->f10;
    slots = D_0021E714 == 1 ? 6 : 12;
    count = 0;
    found = 0;
    for (i = 0; i < slots; i++) {
        Moby *target = vars->f230[i];

        if (target != 0) {
            found++;
            for (j = 0; j < count; j++) {
                if (targets[j] == target) {
                    locks[j] += 1;
                    break;
                }
            }
            if (j == count) {
                targets[count] = target;
                locks[count] = 1;
                count++;
            }
        }
    }
    color = found == slots ? 0x8000FFFF : 0x801020FF;
    for (i = 0; i < count; i++) {
        f32 fade;

        func_L00_005F4188(targets[i], &at, 0);
        at = vu0_add_xyz(at, *D_L05_00221870);
        spin = distance(from, at) / 40.0f;
        level = distance(*hero->f2EFC, at) / 150.0f;
        spin = (D_0021DE40 + moby->fB2) % 200 / 200.0f;
        spin = func_00454328((spin - 0.5f) * 3.14159274f * 2.0f, locks[i] * 0.4f);
        fade = fabs_asm(0.8f - level * 0.6f) + locks[i] * 0.075f;
        mark(hero, moby, color, fade, &at, 0x60, spin);
    }
    if (locked == 0) {
        vu0_q sight = by_address(&aim);
        vu0_q way = vu0_scale_xyz(sight, vu0_const_x(0x42200000));
        f32 fade;

        color = count == slots ? 0xFF0FFFFF : 0xFF0FFF0F;
        at = vu0_add_xyz(from, way);
        moby->f98 = 0;
        far = func_004416B0(&from, &at, 0, moby, 0) != 0 ? distance(from, D_00239860[0]) / 40.0f : 1.0f;
        moby->f98 = moby->f24->f10;
        if (far < *reach) {
            *reach = func_00475FB0(*reach, far, 0.23861672f);
        } else {
            *reach = func_00475FB0(*reach, far, 0.034792762f);
        }
        at = vu0_add_xyz(vu0_add_xyz(*D_L05_00221870, from), vu0_scale_xyz(way, vu0_load_x(*reach)));
        level = distance(*hero->f2EFC, at) / 150.0f;
        fade = fabs_asm(0.9f - level * 0.65f);
        mark(hero, moby, color, fade, &at, 0x23, 0.0f);
        result = at;
    } else {
        result = moby->f10;
    }
    if (next != 0 && found != slots) {
        f32 fade;

        func_L00_005F4188(next, &at, 0);
        at = vu0_add_xyz(at, *D_L05_00221870);
        level = distance(*hero->f2EFC, at) / 150.0f;
        fade = fabs_asm(0.7f - level * 0.35f);
        mark(hero, moby, 0x801040FF, fade, &at, 0x60, 0.0f);
    }
    return result;
}
