#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0x31];
    u8 state;
    u8 pad68[0x30];
    s32 timer;
} Body;

typedef struct {
    u8 pad00[0x270];
    vu0_q limit;
    u8 pad280[0x30];
    Body *body;
    u8 pad2B4[4];
    void *first;
    void *second;
    u8 pad2C0[0x10];
    s32 delay;
    u8 pad2D4[4];
    u32 mask;
} Rig;

extern u8 *func_00511D08(void *);
extern void vehicle_exit_driver(Rig *, void *, s32, s32);
extern void vehicle_exit_passenger(Rig *, void *, s32, s32);
extern void hero_kill(u8 *, s32);
extern f32 vehicle_rider_eject_height;

/* When the body has fallen past the limit, detaches both riders and puts the body into its rest
 * state. */
void vehicle_eject_fallen_riders(Rig *rig, f32 margin) {
    s32 fallen = 0;
    u8 *rider;

    if (vu0_lane_z(rig->body->position) + margin < vu0_lane_z(rig->limit)) {
        fallen = 1;
    } else if (vu0_lane_z(rig->body->position) < vehicle_rider_eject_height) {
        fallen = 1;
    }
    if ((u8)fallen) {
        rider = func_00511D08(rig->first);
        if (rider != 0) {
            rider[0x2662] = 2;
            vehicle_exit_driver(rig, rig->first, 0, 0);
            hero_kill(rider, 1);
            rider[0x2662] = 1;
        }
        rider = func_00511D08(rig->second);
        if (rider != 0) {
            rider[0x2662] = 2;
            vehicle_exit_passenger(rig, rig->second, 1, 0);
            hero_kill(rider, 1);
            rider[0x2662] = 1;
        }
        rig->body->timer = 0;
        rig->body->flags |= 0x41;
        rig->mask &= 0xFFFFFCFF;
        rig->body->state = 7;
        rig->delay = 0x19;
    }
}
