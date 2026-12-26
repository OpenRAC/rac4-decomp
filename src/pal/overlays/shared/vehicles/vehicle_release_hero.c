#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad[0x2B8]; s32 driver; s32 passenger; u8 pad2C0[0x2D8 - 0x2C0]; s32 flags; } SeatVehicle;
typedef struct { u8 pad[0x2EF4]; SeatVehicle *vehicle; u8 pad2[0x2F18 - 0x2EF8]; s32 seat_state; } P_006F45A8;
#include "pal/profile_001721E0.h"

/* Takes a hero out of the vehicle seat he holds: clears the driver or passenger pointer
   according to the seat state and, when the next player number matches `local_client_index`, changes three
   vehicle flags, then clears the hero's vehicle and seat state. From rac3-decomp's func_L39_006683F8. */
void vehicle_release_hero(P_006F45A8 *hero, s32 next_player) {
    SeatVehicle *vehicle;
    s32 seat_state;
    next_player = next_player + 1;
    if (next_player >= 10) next_player = 0;
    vehicle = hero->vehicle;
    if (vehicle == 0) return;
    seat_state = hero->seat_state;
    if (seat_state == 5 || seat_state == 3) {
        vehicle->driver = 0;
        if (online_session_state_pal.f10 == next_player) {
            hero->vehicle->flags |= 4;
            hero->vehicle->flags |= 2;
            hero->vehicle->flags &= 0xFFFFFFDF;
        }
    } else if (seat_state == 6 || seat_state == 4) {
        vehicle->passenger = 0;
    }
    hero->vehicle = 0;
    hero->seat_state = 0;
}
