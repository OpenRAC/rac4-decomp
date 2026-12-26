/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xBC - 0x20];
    s16 kind;
} Moby;

/* What sets one sort of vehicle apart. */
typedef struct {
    u8 pad0[0x30];
    f32 reach;
    u8 pad34[0xAC - 0x34];
    f32 (*floor)(Moby *);
    s32 (*ready)(Moby *);
} Kind;

typedef struct Vehicle Vehicle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2EC - 0xB0];
    Moby *held;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;
    u8 pad25D0[4];
    s32 state_kind;
    u8 pad25D8[0x2E20 - 0x25D8];
    f32 health;
    u8 pad2E24[0x2EE8 - 0x2E24];
    s32 carried_moby;
    u8 pad2EEC[8];
    Vehicle *vehicle;
    u8 pad2EF8[0x2F14 - 0x2EF8];
    s32 team;
} Hero;

struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
    u8 pad2EC[0x324 - 0x2EC];
    Kind *kind;
};

typedef struct {
    u8 pad0[0x32];
    u8 f32;
    u8 pad33[7];
    u8 f3A;
} MatchRules;

extern s32 is_online_game;
extern MatchRules *match_rules;
extern u8 vehicle_entry_disabled[];

/* Whether a height is too far from a floor to step in from there. */
static __inline__ s64 off_floor(f32 height, f32 floor) {
    s64 off = 0;

    if (height < floor - 2.5f || floor + 3.0f < height) {
        off = 1;
    }
    return off;
}

/* The square of the way between two points on the ground. */
static __inline__ f32 ground_square(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_xy(vu0_mul(way, way));
    return vu0_read_x(saved[0]);
}

/* Whether the hero may get into a vehicle beside its driver now: the seat is free, he is free, alive and of its team, and
 * near enough. */
s32 vehicle_hero_can_ride_passenger(Vehicle *vehicle, Hero *hero) {
    Kind *kind;
    f32 height;

    if (is_online_game == 1 && match_rules->f32 != 0 && hero->team == 1) {
        return 0;
    }
    if (vehicle->flags & 0x100000) {
        return 0;
    }
    if (vehicle->passenger != 0) {
        return 0;
    }
    if (vehicle_entry_disabled[0] != 0) {
        return 0;
    }
    if (vehicle->driver == 0 && hero->carried_moby == 0) {
        return 0;
    }
    if (is_online_game == 1 && match_rules->f3A == 0 && hero->carried_moby != 0) {
        return 0;
    }
    if (hero->held != 0 && hero->held->kind == 0x10C3) {
        return 0;
    }
    switch (hero->state_kind) {
    case 0x14:
    case 0x18:
    case 0x19:
        return 0;
    }
    switch (hero->state) {
    case 0x37:
    case 0x68:
    case 0x6A:
    case 0x71:
    case 0x76:
    case 0x7A:
    case 0x7B:
    case 0x7E:
    case 0x7F:
    case 0x81:
    case 0x8E:
        return 0;
    }
    if (hero->state == 0x31) {
        if (hero->vehicle != vehicle) {
            return 0;
        }
        if (vehicle->driver != hero) {
            return 0;
        }
    }
    if (hero->health <= 0.0f || vehicle->health <= 0.0f) {
        return 0;
    }
    if (is_online_game == 1) {
        if (vehicle->driver != 0 && vehicle->driver->team != hero->team) {
            return 0;
        }
        if (vehicle->flags & 0x400) {
            if ((vehicle->flags & 0x100) && hero->team != 0) {
                return 0;
            }
            if ((vehicle->flags & 0x200) && hero->team != 1) {
                return 0;
            }
        }
    }
    kind = vehicle->kind;
    if (kind->floor != 0) {
        height = kind->floor(vehicle->moby);
    } else {
        height = ((f32 *)&vehicle->moby->pos)[2];
    }
    if (off_floor(vec_z(hero->pos), height) & 0xFF) {
        return 0;
    }
    if (20.0f < ground_square(hero->pos, vehicle->moby->pos)) {
        return 0;
    }
    if (kind->ready != 0 && kind->ready(vehicle->moby) == 0) {
        return 0;
    }
    return 1;
}
