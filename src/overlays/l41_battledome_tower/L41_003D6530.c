/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x218];
    f32 f218;
    s32 f21C;
} Vars;

typedef struct {
    vu0_q f0;
    u8 pad10[0x20 - 0x10];
    u8 f20;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
    u8 pad2B4[0x2E8 - 0x2B4];
    f32 f2E8;
    u8 pad2EC[0x30C - 0x2EC];
    s32 f30C;
} Unit;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Vehicle;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    Vehicle *f2EFC;
    u8 pad2F00[0x2F14 - 0x2F00];
    s32 f2F14;
} Player;

typedef struct {
    u8 f0;
} Flag;

extern Player *D_00344C38[10];

extern void func_L00_005F1778(void *, void *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Unit *func_0053CC58(s32);
extern s32 func_L01_00642A08(void);
extern s32 func_0053F550(void *);
extern s32 func_00526470(void *);

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether the player drives in state 0x31. */
static __inline__ s32 is_riding(Player *player) {
    Flag on;

    on.f0 = 0;
    if (player->f2EFC != 0 && player->f2EFC->f27B != 0) {
        on.f0 = player->f25CC == 0x31;
    }
    return on.f0;
}

/* Finds the nearest enemy unit in range that can be seen from a point, or else the nearest enemy player. */
Moby *func_L41_003D6530(Moby *moby, vu0_q *from) {
    Vars *vars = moby->fAC;
    Moby *best = 0;
    Moby *target;
    f32 nearest;
    f32 length2;
    s32 i;

    if (vars->f21C == -2) {
        return 0;
    }
    nearest = vars->f218 * vars->f218;
    {
        Unit *unit;

        for (i = 0, unit = func_0053CC58(0); i < func_L01_00642A08(); i++, unit = func_0053CC58(i)) {
            vu0_q point;
            vu0_q start;
            vu0_q step;

            if (unit == 0) {
                continue;
            }
            target = unit->f2B0;
            if (target == 0 || target->f20 == 0xFE || target->f20 == 0xFD) {
                continue;
            }
            if (unit->f2E8 <= 0.0f) {
                continue;
            }
            if (target->f67 >= 9 && target->f67 <= 11) {
                continue;
            }
            if (unit->f30C == vars->f21C || unit->f30C >= 2) {
                continue;
            }
            func_L00_005F1778(target, &point, 0);
            length2 = distance2(*from, point);
            if (length2 < nearest) {
                step = vu0_sub_xyz(point, *from);
                step = vu0_resize_at(&step, 0.5f);
                start = vu0_add_xyz(*from, step);
                if (coll_test_line(&start, &point, 0x1002, target, 0) == 0) {
                    nearest = length2;
                    best = target;
                }
            }
        }
    }
    if (best != 0) {
        return best;
    }
    {
        Player *player;

        for (i = 0, player = D_00344C38[0]; i < 10; i++, player = D_00344C38[i]) {
            vu0_q start;
            vu0_q point;
            vu0_q step;

            if (player == 0) {
                continue;
            }
            target = player->f2EF0;
            if (player->f2E20 <= 0.0f || player->f25CC == 0x39 || player->f25CC == 0x68 || player->f25CC == 0x6A ||
                player->f25CC == 0x76 || player->f25CC == 0x7A || player->f25CC == 0x7B || player->f25CC == 0x7E ||
                player->f25CC == 0x7F || player->f25CC == 0x94 || player->f25CC == 0x99 || func_0053F550(player)) {
                continue;
            }
            if (is_riding(player)) {
                continue;
            }
            if (func_00526470(player) == 0) {
                continue;
            }
            if (player->f2F14 == vars->f21C) {
                continue;
            }
            point = vu0_scale_xyz(target->f0, vu0_lit_x(0.0009765625f));
            point = vu0_set_w(point, vu0_w_bits(0));
            length2 = distance2(*from, point);
            if (length2 < nearest) {
                step = vu0_sub_xyz(point, *from);
                step = vu0_resize_at(&step, 0.5f);
                start = vu0_add_xyz(*from, step);
                if (coll_test_line(&start, &point, 0x1002, target, 0) == 0) {
                    nearest = length2;
                    best = target;
                }
            }
        }
    }
    return best;
}
