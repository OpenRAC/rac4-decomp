/* cflags: @divpad -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { u8 pad0[0x14]; s32 f14; } Info;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *f2EF0;
    u8 pad2EF4[0x2F04 - 0x2EF4];
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
    u8 pad2F10[0x2F28 - 0x2F10];
    Info *f2F28;
} Hero;
typedef struct {
    u8 pad0[0x1F0];
    vu0_q f1F0;
    vu0_q f200;
    u8 pad210[0x250 - 0x210];
    vu0_q f250;
    u8 pad260[0x2B8 - 0x260];
    Hero *f2B8;
    Hero *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2E0 - 0x2DC];
    u8 f2E0;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 f2F0;
} Vehicle;
typedef struct {
    u8 pad0[0x170];
    Vehicle *f170;
    u8 pad174[0x2A0 - 0x174];
    vu0_q f2A0;
} Pvars;
struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Pvars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
};

extern void func_L01_006B31B0(Moby *);
extern void func_L01_006B3270(Moby *);
extern void hover_ship_steer(Moby *);
extern void func_L05_00466058(Moby *);
extern void func_L04_00661558(Vehicle *, f32);
extern s32 D_0021E694;
extern s32 current_level;

/* The length of v's x, y and z. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Whether vehicle stands: no input, no climb and next to no speed. */
static __inline__ s32 is_still(Vehicle *vehicle, f32 speed) {
    if (vehicle->f2E0 == 0 && vu0_lane_z(vehicle->f250) == 0.0f && speed < 0.0016666668f) {
        return 1;
    }
    return 0;
}

/* Moves a ridden vehicle and carries its two riders' mobys along; the vehicle's speed is set to 0 when it stands. */
void func_L05_00464528(Moby *moby) {
    Pvars *pvars = moby->fAC;
    Vehicle *vehicle;
    Hero *hero;
    f32 len;

    vehicle = pvars->f170;
    func_L01_006B31B0(moby);
    hero = vehicle->f2B8;
    if (hero != 0 && (hero->f266D != 0 || (hero->f2F28 != 0 && (hero->f2F28->f14 & 4)))) {
        hover_ship_steer(moby);
    } else {
        func_L05_00466058(moby);
    }
    vehicle->f250 = pvars->f2A0;
    len = length_of(vehicle->f250);
    vehicle->f2F0 = len;
    if ((u8)is_still(vehicle, len)) {
        vehicle->f2F0 = 0.0f;
    }
    if (D_0021E694 == 1) {
        vehicle->f2E0 = 0;
    }
    if (current_level == 14 || current_level == 34) {
        func_L04_00661558(vehicle, 100.0f);
    } else {
        func_L04_00661558(vehicle, 50.0f);
    }
    if (vehicle->f2B8 != 0) {
        vehicle->f2B8->f2EF0->f10 = moby->f10;
        vehicle->f2B8->f2EF0->fF0 = moby->fF0;
    }
    if (vehicle->f2BC != 0) {
        vehicle->f2BC->f2EF0->f10 = moby->f10;
        vehicle->f2BC->f2EF0->fF0 = moby->fF0;
    }
    if (vehicle->f2D8 & 4) {
        if (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0) {
            vehicle->f2B8->f2F04 = vu0_lane_x(moby->f10);
            vehicle->f2B8->f2F08 = vu0_lane_y(moby->f10);
            vehicle->f2B8->f2F0C = vu0_lane_z(moby->f10);
        }
        if (vehicle->f2BC != 0 && vehicle->f2BC->f266D != 0) {
            vehicle->f2BC->f2F04 = vu0_lane_x(moby->f10);
            vehicle->f2BC->f2F08 = vu0_lane_y(moby->f10);
            vehicle->f2BC->f2F0C = vu0_lane_z(moby->f10);
        }
        vehicle->f1F0 = moby->f10;
        vehicle->f200 = moby->fF0;
    }
    func_L01_006B3270(moby);
}
