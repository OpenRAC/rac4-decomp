#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 f0;
    u8 pad4[0x2669];
    u8 is_local;
    u8 pad266E[0x88A];
    void *vehicle;
    u8 pad2EFC[0x1C];
    s32 seat_state;
} Type1;

typedef struct {
    u8 pad0[0x67];
    u8 state;
} Type2;

typedef struct {
    u8 pad0[0x2B0];
    Type2 *moby;
    u8 pad2B4[0x34];
    f32 health;
    u8 pad2EC[0x18];
    s32 f304;
    u8 pad308[0x38];
} Type3;

typedef struct {
    u8 pad0[0x254];
    s32 f254;
} Type4;

extern void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 *hero_count_ptr;
extern u8 online_session_state_short[];
extern Type1 *hero_list[];
extern Type3 vehicle_list[];
s32 vehicle_list_count_l41 = 0;

/* Sends vehicle events: for local heroes in seat state 2 or 3 to their vehicle, and event 6 for
   every destroyed vehicle not already in state 7, 9, 10 or 11. */
void vehicle_send_pending_events(void) {
    Type1 *hero;
    Type1 *rider;
    Type3 *vehicle;
    s32 i;
    s32 seat_state;
    u8 vehicle_state;

    for (i = 0; i < *hero_count_ptr; i++) {
        hero = hero_list[i];
        if (hero != 0 && hero->is_local != 0) {
            seat_state = 0;
            switch (hero->seat_state) {
            case 1:
            case 4:
                seat_state = 0;
                break;
            case 2:
            case 3:
                seat_state = 1;
                break;
            }
            if (seat_state != 0) {
                rider = hero_list[i];
                if (rider->vehicle != 0) {
                    func_L00_006EF5C0(rider->vehicle, rider->f0, seat_state, ((Type4 *)online_session_state_short)->f254);
                } else {
                    rider->seat_state = 0;
                }
            }
        }
    }
    for (i = 0; i < vehicle_list_count_l41; i++) {
        vehicle = &vehicle_list[i];
        if (vehicle != 0 && vehicle->moby != 0 && vehicle->health <= 0.0f) {
            vehicle_state = vehicle->moby->state;
            if (vehicle_state != 7 && vehicle_state != 9 && vehicle_state != 11 && vehicle_state != 10) {
                vehicle->f304 = 0;
                func_L00_006EF5C0(vehicle, 0xFFFFFFFF, 6, ((Type4 *)online_session_state_short)->f254);
            }
        }
    }
}
