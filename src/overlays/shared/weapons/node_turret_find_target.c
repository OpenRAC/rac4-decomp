/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} TargetVehicle;

typedef struct {
    u8 pad0[0x2B0];
    vu0_q *moby;
} Vehicle;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xCC];
    vu0_q *moby;
    Vehicle *vehicle;
    s32 pad2EF8;
    TargetVehicle *view_camera;
    u8 pad2F00[0x14];
    s32 team;
} Hero;

typedef struct {
    u8 pad0[0x31C];
    s32 team;
    u8 pad320[0x20];
    f32 range;
    u8 pad344[8];
    f32 vehicle_range;
} Vars;

extern Hero *hero_pointers[];

extern s32 hero_net_is_responsive(void *);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 turret_target_is_vehicle(void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Returns whether the hero is in the given state on a seat whose flag is set. */
static __inline__ s32 is_seated(Hero *hero, s32 state) {
    Flag seated;

    if (hero->view_camera != NULL) {
        seated.f = 0;
        if (hero->view_camera->f27B != 0) {
            seated.f = hero->state == state;
        }
    } else {
        seated.f = 0;
    }
    return seated.f;
}

/* Returns the squared distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(d), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Finds the nearest player of another team that is alive, in range and in sight; players in vehicles have a range of their own. */
void *node_turret_find_target(void *unused, Vars *pvars, vu0_q *origin) {
    f32 range;
    f32 vehicle_range;
    f32 nearest;
    vu0_q *nearest_target;
    s32 i;

    if (pvars->team == -2) {
        return NULL;
    }
    nearest_target = NULL;
    range = pvars->range * pvars->range;
    vehicle_range = pvars->vehicle_range * pvars->vehicle_range;
    nearest = vehicle_range > range ? vehicle_range : range;
    for (i = 0; i < 10; i++) {
        vu0_q start;
        vu0_q end;
        vu0_q *target;
        s32 in_vehicle;
        f32 distance;
        f32 limit;

        if (hero_pointers[i] == NULL || hero_pointers[i]->team == pvars->team
            || !hero_net_is_responsive(hero_pointers[i]) || hero_pointers[i]->health <= 0.0f
            || hero_pointers[i]->state == 0x39
            || hero_pointers[i]->state == 0x68
            || hero_pointers[i]->state == 0x6A
            || hero_pointers[i]->state == 0x76
            || hero_pointers[i]->state == 0x7A
            || hero_pointers[i]->state == 0x7B
            || hero_pointers[i]->state == 0x7E
            || hero_pointers[i]->state == 0x7F
            || hero_pointers[i]->state == 0x94
            || hero_pointers[i]->state == 0x99
            || hero_vehicle_is_wrecked(hero_pointers[i]) || is_seated(hero_pointers[i], 0x31)) {
            continue;
        }
        target = hero_pointers[i]->moby;
        in_vehicle = 0;
        if (hero_pointers[i]->vehicle != NULL) {
            target = hero_pointers[i]->vehicle->moby;
            in_vehicle = turret_target_is_vehicle(target);
        }
        end = vu0_scale_xyz(*target, vu0_lit_x(0.0009765625f));
        end = vu0_set_w(end, vu0_w_bits(0));
        distance = distance_squared(*origin, end);
        limit = range;
        if (in_vehicle) {
            limit = vehicle_range;
        }
        if (distance < nearest && distance < limit) {
            vu0_q step = vu0_sub_xyz(end, *origin);
            step = vu0_resize_at(&step, 0.7f);

            start = vu0_add_xyz(*origin, step);
            if (!coll_test_line(&start, &end, 0x1002, target, 0)) {
                nearest = distance;
                nearest_target = target;
            }
        }
    }
    return nearest_target;
}
