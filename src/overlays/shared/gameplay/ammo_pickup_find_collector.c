/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2669 - 0xB0];
    u8 f2669;
    u8 pad266A[0x26E4 - 0x266A];
    void *f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    f32 f2E24;
    f32 f2E28;
} Hero;

typedef struct {
    u8 pad0[0x5C];
    u8 f5C;
    u8 pad5D[0x13];
    s32 f70;
    s32 f74;
    u8 pad78[4];
    f32 f7C;
    u8 f80;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

extern Hero *hero_pointers[];
extern s32 D_0021E878;
extern s32 func_00453568(void *);
extern f32 func_0047AEB0(vu0_q point);
extern void func_L01_00590358(s32, s32 *);
extern s32 weapon_get_max_ammo(void *, s32);
extern s32 weapon_get_ammo(void *, s32);
extern Hero *func_L00_00508518(void);

/* The first player where there is none. */
static __inline__ Hero *hero_or_default(Hero *hero) {
    if (hero != NULL) {
        return hero;
    }
    return func_L00_00508518();
}

/* The distance of two points. */
static __inline__ f32 distance_xyz(const vu0_q *a, const vu0_q *b, vu0_q weight) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(*a, *b)), weight), saved));
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 squared_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    saved[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b)));
    return vu0_read_x(saved[0]);
}

/* Tells whether a player is out of reach on the ground. */
static __inline__ s32 farther_xy(Moby *moby, Hero *hero) {
    f32 squared = squared_xy(&moby->f10, &hero->fA0);

    return hero->f2E24 * hero->f2E24 < squared;
}

/* Tells whether a player is within reach on the ground. */
static __inline__ s32 nearer_xy(Moby *moby, Hero *hero) {
    f32 squared = squared_xy(&moby->f10, &hero->fA0);

    return squared < hero->f2E24 * hero->f2E24;
}

/* The difference in height of the item and a player. */
static __inline__ f32 height_gap(Moby *moby, Hero *hero) {
    Hero *h = hero_or_default(hero);

    return __builtin_fabsf(vec_z(moby->f10) - vu0_lane_z(h->fA0));
}

/* Picks the nearest player within reach that can take the item, stores its index and returns whether one was
 * found. */
s32 ammo_pickup_find_collector(Moby *moby, s32 force) {
    Vars *pvars = moby->fAC;
    Hero *hero;
    s32 i;
    s32 nearest_index = -1;
    f32 best = 99999.0f;

    pvars->f74 = -1;
    func_00453568(&pvars->f80);
    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != NULL && hero->f2E20 != 0.0f) {
            f32 limit = pvars->f7C - 2.0f;
            s32 flag = 0;
            f32 height;
            s32 count;
            f32 distance;

            if (D_0021E878 != 0) {
                height = func_0047AEB0(moby->f10);
            } else {
                height = vu0_lane_z(moby->f10);
            }
            if (height < limit || hero->f2669 != 0) {
                flag = 1;
            }
            if ((u8)flag) {
                distance = distance_xyz(&hero->fA0, &moby->f10, vu0_ones());
                if (distance < best) {
                    best = distance;
                    nearest_index = i;
                    continue;
                }
            }
            func_L01_00590358(0, &pvars->f70);
            count = weapon_get_max_ammo(hero->f26E4, pvars->f70);
            if (weapon_get_ammo(hero->f26E4, pvars->f70) >= count) {
                continue;
            }
            if (height_gap(moby, hero) > hero->f2E28) {
                continue;
            }
            if ((u8)farther_xy(moby, hero)) {
                continue;
            }
            if (height_gap(moby, hero) < hero->f2E28 && (u8)nearer_xy(moby, hero)) {
                pvars->f80 = 3;
                if (pvars->f5C == 0 && force == 0) {
                    continue;
                }
            }
            distance = distance_xyz(&hero->fA0, &moby->f10, vu0_ones());
            if (distance < best) {
                best = distance;
                nearest_index = i;
            }
        }
    }
    if (nearest_index != -1) {
        pvars->f74 = nearest_index;
        return 1;
    }
    return 0;
}
