/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
    Player *gunner;
    u8 pad2C0[0x18];
    s32 flags;
    u8 pad2DC[4];
    u8 moving;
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

extern s32 D_0021E714;
extern s32 D_0021E298;

extern void func_L01_006B8778(void);
extern void func_L01_006B8838(void *);
extern void func_L05_00467478(void *);
extern void func_L05_00467238(void *);
extern void func_L04_00666330(Vehicle *, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Moves a hovering vehicle for this frame and takes its driver and gunner along. */
void func_L05_00465708(Moby *moby) {
    Vars *vars = ((Object *)moby)->vars;
    Vehicle *vehicle = vars->vehicle;
    f32 speed;
    s32 still;

    func_L01_006B8778();
    if (vehicle->driver && (vehicle->driver->local || (vehicle->driver->seat && (vehicle->driver->seat->flags & 4)))) {
        func_L05_00467478(moby);
    } else {
        func_L05_00467238(moby);
    }
    vehicle->velocity = vars->velocity;
    speed = length_of(vehicle->velocity);
    still = 0;
    vehicle->speed = speed;
    if (!vehicle->moving && vu0_lane_z(vehicle->velocity) == 0.0f && speed < 0.002f) {
        still = 1;
    }
    if ((u8)still) {
        vehicle->speed = 0.0f;
    }
    if (D_0021E714 == 1) {
        vehicle->moving = 0;
    }
    if (D_0021E298 == 0xE || D_0021E298 == 0x22) {
        func_L04_00666330(vehicle, 100.0f);
    } else {
        func_L04_00666330(vehicle, 50.0f);
    }
    if (vehicle->driver) {
        vehicle->driver->moby->position = moby->position;
        vehicle->driver->moby->rotation = moby->rotation;
    }
    if (vehicle->gunner) {
        vehicle->gunner->moby->position = moby->position;
        vehicle->gunner->moby->rotation = moby->rotation;
    }
    if (vehicle->flags & 4) {
        if (vehicle->driver && vehicle->driver->local) {
            vehicle->driver->place[0] = vu0_lane_x(moby->position);
            vehicle->driver->place[1] = vu0_lane_y(moby->position);
            vehicle->driver->place[2] = vu0_lane_z(moby->position);
        }
        if (vehicle->gunner && vehicle->gunner->local) {
            vehicle->gunner->place[0] = vu0_lane_x(moby->position);
            vehicle->gunner->place[1] = vu0_lane_y(moby->position);
            vehicle->gunner->place[2] = vu0_lane_z(moby->position);
        }
        vehicle->position = moby->position;
        vehicle->rotation = moby->rotation;
    }
    func_L01_006B8838(moby);
}
