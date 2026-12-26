/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD0];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 pad0[0x14];
    s32 flags;
} Seat;

typedef struct {
    u8 pad0[0x266D];
    u8 local;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x10];
    f32 place[3];
    u8 pad2F10[0x18];
    Seat *seat;
} Player;

typedef struct {
    u8 pad0[0x1F0];
    vu0_q position;
    vu0_q rotation;
    u8 pad210[0x40];
    vu0_q velocity;
    u8 pad260[0x58];
    Player *driver;
    Player *passenger;
    u8 pad2C0[0x18];
    s32 flags;
    u8 pad2DC[4];
    u8 airborne;
    u8 pad2E1[0xF];
    f32 speed;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x12C];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Object;

extern s32 is_multiplayer;
extern s32 D_0021E298;

extern void squad_mobys_hide_collision(void);
extern void squad_mobys_restore_collision(void *);
extern void hover_ship_steer(void *);
extern void hover_ship_drift(void *);
extern void vehicle_eject_fallen_riders(Vehicle *, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Moves a hovering vehicle for this frame and takes its driver and gunner along. */
void hover_ship_move_ridden(Moby *moby) {
    Vars *vars = ((Object *)moby)->vars;
    Vehicle *vehicle = vars->vehicle;
    f32 speed;
    s32 still;

    squad_mobys_hide_collision();
    if (vehicle->driver && (vehicle->driver->local || (vehicle->driver->seat && (vehicle->driver->seat->flags & 4)))) {
        hover_ship_steer(moby);
    } else {
        hover_ship_drift(moby);
    }
    vehicle->velocity = vars->velocity;
    speed = length_of(vehicle->velocity);
    still = 0;
    vehicle->speed = speed;
    if (!vehicle->airborne && vu0_lane_z(vehicle->velocity) == 0.0f && speed < 0.002f) {
        still = 1;
    }
    if ((u8)still) {
        vehicle->speed = 0.0f;
    }
    if (is_multiplayer == 1) {
        vehicle->airborne = 0;
    }
    if (D_0021E298 == 0xE || D_0021E298 == 0x22) {
        vehicle_eject_fallen_riders(vehicle, 100.0f);
    } else {
        vehicle_eject_fallen_riders(vehicle, 50.0f);
    }
    if (vehicle->driver) {
        vehicle->driver->moby->position = moby->position;
        vehicle->driver->moby->rotation = moby->rotation;
    }
    if (vehicle->passenger) {
        vehicle->passenger->moby->position = moby->position;
        vehicle->passenger->moby->rotation = moby->rotation;
    }
    if (vehicle->flags & 4) {
        if (vehicle->driver && vehicle->driver->local) {
            vehicle->driver->place[0] = vu0_lane_x(moby->position);
            vehicle->driver->place[1] = vu0_lane_y(moby->position);
            vehicle->driver->place[2] = vu0_lane_z(moby->position);
        }
        if (vehicle->passenger && vehicle->passenger->local) {
            vehicle->passenger->place[0] = vu0_lane_x(moby->position);
            vehicle->passenger->place[1] = vu0_lane_y(moby->position);
            vehicle->passenger->place[2] = vu0_lane_z(moby->position);
        }
        vehicle->position = moby->position;
        vehicle->rotation = moby->rotation;
    }
    squad_mobys_restore_collision(moby);
}
