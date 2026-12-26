/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x218];
    f32 range;
    s32 team;
} Vars;

typedef struct {
    vu0_q bounding_sphere;
    u8 pad10[0x20 - 0x10];
    u8 state;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x2E8 - 0x2B4];
    f32 health;
    u8 pad2EC[0x30C - 0x2EC];
    s32 team;
} Unit;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Vehicle;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    Vehicle *view_camera;
    u8 pad2F00[0x2F14 - 0x2F00];
    s32 team;
} Player;

typedef struct {
    u8 f0;
} Flag;

extern Player *hero_list_full[10];

extern void moby_get_aim_point(void *, void *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Unit *vehicle_get(s32);
extern s32 func_L01_00642A08(void);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 hero_net_is_responsive(void *);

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
    if (player->view_camera != 0 && player->view_camera->f27B != 0) {
        on.f0 = player->state == 0x31;
    }
    return on.f0;
}

/* Finds the nearest enemy unit in range that can be seen from a point, or else the nearest enemy player. */
Moby *turret_find_nearest_enemy(Moby *moby, vu0_q *from) {
    Vars *vars = moby->pvars;
    Moby *best = 0;
    Moby *target;
    f32 nearest;
    f32 length2;
    s32 i;

    if (vars->team == -2) {
        return 0;
    }
    nearest = vars->range * vars->range;
    {
        Unit *unit;

        for (i = 0, unit = vehicle_get(0); i < func_L01_00642A08(); i++, unit = vehicle_get(i)) {
            vu0_q point;
            vu0_q start;
            vu0_q step;

            if (unit == 0) {
                continue;
            }
            target = unit->moby;
            if (target == 0 || target->state == 0xFE || target->state == 0xFD) {
                continue;
            }
            if (unit->health <= 0.0f) {
                continue;
            }
            if (target->f67 >= 9 && target->f67 <= 11) {
                continue;
            }
            if (unit->team == vars->team || unit->team >= 2) {
                continue;
            }
            moby_get_aim_point(target, &point, 0);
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

        for (i = 0, player = hero_list_full[0]; i < 10; i++, player = hero_list_full[i]) {
            vu0_q start;
            vu0_q point;
            vu0_q step;

            if (player == 0) {
                continue;
            }
            target = player->moby;
            if (player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A ||
                player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E ||
                player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || hero_vehicle_is_wrecked(player)) {
                continue;
            }
            if (is_riding(player)) {
                continue;
            }
            if (hero_net_is_responsive(player) == 0) {
                continue;
            }
            if (player->team == vars->team) {
                continue;
            }
            point = vu0_scale_xyz(target->bounding_sphere, vu0_lit_x(0.0009765625f));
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
