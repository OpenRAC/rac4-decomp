/* cflags: @divpad -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { u8 pad0[0x14]; s32 flags; } PlayerNetRecord;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x2F04 - 0x2EF4];
    f32 f2F04;
    f32 last_position_y;
    f32 last_position_z;
    u8 pad2F10[0x2F28 - 0x2F10];
    PlayerNetRecord *net_player;
} Hero;
typedef struct {
    u8 pad0[0x1F0];
    vu0_q position;
    vu0_q rotation;
    u8 pad210[0x250 - 0x210];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[0x2E0 - 0x2DC];
    u8 airborne;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 speed;
} Vehicle;
typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x2A0 - 0x174];
    vu0_q velocity;
} HoverShipVars;
struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    HoverShipVars *pvars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
};

extern void squad_mobys_hide_collision(Moby *);
extern void squad_mobys_restore_collision(Moby *);
extern void hover_ship_steer(Moby *);
extern void hover_ship_drift(Moby *);
extern void vehicle_eject_fallen_riders(Vehicle *, f32);
extern s32 is_multiplayer;
extern s32 current_level;

/* The length of v's x, y and z. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Whether vehicle stands: no input, no climb and next to no speed. */
static __inline__ s32 is_still(Vehicle *vehicle, f32 speed) {
    if (vehicle->airborne == 0 && vu0_lane_z(vehicle->velocity) == 0.0f && speed < 0.0016666668f) {
        return 1;
    }
    return 0;
}

/* Moves a ridden vehicle and carries its two riders' mobys along; the vehicle's speed is set to 0 when it stands. */
void hover_ship_move_ridden(Moby *moby) {
    HoverShipVars *pvars = moby->pvars;
    Vehicle *vehicle;
    Hero *hero;
    f32 len;

    vehicle = pvars->vehicle;
    squad_mobys_hide_collision(moby);
    hero = vehicle->driver;
    if (hero != 0 && (hero->is_local != 0 || (hero->net_player != 0 && (hero->net_player->flags & 4)))) {
        hover_ship_steer(moby);
    } else {
        hover_ship_drift(moby);
    }
    vehicle->velocity = pvars->velocity;
    len = length_of(vehicle->velocity);
    vehicle->speed = len;
    if ((u8)is_still(vehicle, len)) {
        vehicle->speed = 0.0f;
    }
    if (is_multiplayer == 1) {
        vehicle->airborne = 0;
    }
    if (current_level == 14 || current_level == 34) {
        vehicle_eject_fallen_riders(vehicle, 100.0f);
    } else {
        vehicle_eject_fallen_riders(vehicle, 50.0f);
    }
    if (vehicle->driver != 0) {
        vehicle->driver->moby->position = moby->position;
        vehicle->driver->moby->fF0 = moby->fF0;
    }
    if (vehicle->passenger != 0) {
        vehicle->passenger->moby->position = moby->position;
        vehicle->passenger->moby->fF0 = moby->fF0;
    }
    if (vehicle->flags & 4) {
        if (vehicle->driver != 0 && vehicle->driver->is_local != 0) {
            vehicle->driver->f2F04 = vu0_lane_x(moby->position);
            vehicle->driver->last_position_y = vu0_lane_y(moby->position);
            vehicle->driver->last_position_z = vu0_lane_z(moby->position);
        }
        if (vehicle->passenger != 0 && vehicle->passenger->is_local != 0) {
            vehicle->passenger->f2F04 = vu0_lane_x(moby->position);
            vehicle->passenger->last_position_y = vu0_lane_y(moby->position);
            vehicle->passenger->last_position_z = vu0_lane_z(moby->position);
        }
        vehicle->position = moby->position;
        vehicle->rotation = moby->fF0;
    }
    squad_mobys_restore_collision(moby);
}
