/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
} Kind;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Kind *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xB2 - 0x9C];
    s16 fB2;
} Moby;

typedef struct {
    u8 pad0[0x230];
    Moby *f230[12];
} Vars;

extern vu0_q D_L05_002217B0;
vu0_q *D_L05_002217C0 = &D_L05_002217B0;
extern s32 game_frame_count;
extern s32 D_0021E694;
extern vu0_q D_0023F2A0;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void func_L00_005F1778(Moby *, vu0_q *, s32);
extern void func_L01_00539B70(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved));
}

static __inline__ f32 distance_slot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    saved[1] = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved);
    return vu0_read_x(saved[1]);
}

/* The vector at an address. */
static __inline__ vu0_q by_address(const vu0_q *v) {
    return *v;
}

/* One more lock on target j. */
static __inline__ void more(s32 *t, s32 j) { *(s32 *)((u32)t + (j << 2)) += 1; }
/* Draws the mark of a gun at a point when the hero's marks are on. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 fade, vu0_q *at, s32 kind, f32 spin) {
    if (hero->f266D != 0) {
        func_L01_00539B70(hero->f14->f4C(hero), moby, color, fade, at, kind, -1, 4, spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Draws a mark on each locked target once, turned further the more locks it has, then (unless
   quiet) a mark where the line of fire ends and one on the next target. Returns the aim point,
   or the moby's position when quiet. */
vu0_q lock_on_draw_marks(Moby *moby, Vars *vars, Hero *hero, vu0_q aim, f32 *reach_fraction, Moby *next, s32 quiet) {
    Moby *targets[12];
    s32 counts[12];
    vu0_q from;
    vu0_q at;
    vu0_q result;
    s32 lock_slots;
    s32 target_count;
    s32 lock_count;
    s32 color;
    s32 i;
    f32 distance_fraction;
    f32 spin;
    f32 level;

    /* FAKEMATCH: the twin func_L01_004EBD70 takes the two arms' points from two functions; here both are the moby's place. The disc
     * has no trace of the test, but loads the place again for `at`, which it does only behind the join of an if. */
    if (quiet != 0) {
        from = moby->f10;
    } else {
        from = moby->f10;
    }
    lock_slots = D_0021E694 == 1 ? 6 : 12;
    target_count = 0;
    lock_count = 0;
    at = moby->f10;
    for (i = 0; i < lock_slots; i++) {
        Moby *target = vars->f230[i];

        if (target != 0) {
            s32 j;

            lock_count++;
            for (j = 0; j < target_count; j++) {
                if (targets[j] == target) {
                    more(counts, j);
                    break;
                }
            }
            if (j == target_count) {
                targets[target_count] = target;
                counts[target_count] = 1;
                target_count++;
            }
        }
    }
    color = lock_count == lock_slots ? 0x8000FFFF : 0x801020FF;
    for (i = 0; i < target_count; i++) {
        f32 fade;

        func_L00_005F1778(targets[i], &at, 0);
        at = vu0_add_xyz(at, *D_L05_002217C0);
        distance_fraction = distance(from, at) / 40.0f;
        level = distance_slot(*hero->f2EFC, at) / 150.0f;
        spin = (game_frame_count + moby->fB2) % 240 / 240.0f;
        spin = angle_add((spin - 0.5f) * 3.14159274f * 2.0f, counts[i] * 0.4f);
        fade = fabs_asm(0.8f - level * 0.6f) + counts[i] * 0.075f;
        mark(hero, moby, color, fade, &at, 0x60, spin);
    }
    if (quiet == 0) {
        vu0_q sight = by_address(&aim);
        vu0_q way = vu0_scale_xyz(sight, vu0_const_x(0x42200000));

        color = target_count == lock_slots ? 0xFF0FFFFF : 0xFF0FFF0F;
        at = vu0_add_xyz(from, way);
        moby->f98 = 0;
        distance_fraction = coll_test_line(&from, &at, 0, moby, 0) != 0 ? distance(from, D_0023F2A0) / 40.0f : 1.0f;
        moby->f98 = moby->f24->f10;
        if (distance_fraction < *reach_fraction) {
            *reach_fraction = lerp_float(*reach_fraction, distance_fraction, 0.3f);
        } else {
            *reach_fraction = lerp_float(*reach_fraction, distance_fraction, 0.05f);
        }
        way = vu0_scale_xyz(way, vu0_load_x(*reach_fraction));
        at = vu0_add_xyz(vu0_add_xyz(*D_L05_002217C0, from), way);
        level = distance(*hero->f2EFC, at) / 150.0f;
        mark(hero, moby, color, fabs_asm(0.9f - level * 0.65f), &at, 0x23, 0.0f);
        result = at;
    } else {
        result = moby->f10;
    }
    if (next != 0 && lock_count != lock_slots) {
        func_L00_005F1778(next, &at, 0);
        at = vu0_add_xyz(at, *D_L05_002217C0);
        level = distance(*hero->f2EFC, at) / 150.0f;
        mark(hero, moby, 0x801040FF, fabs_asm(0.7f - level * 0.35f), &at, 0x60, 0.0f);
    }
    return result;
}
