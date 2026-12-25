#include "common.h"
#include "names/pal/levels.h"

typedef struct { u8 pad[0x2B8]; s32 x2B8; s32 x2BC; u8 pad2C0[0x2D8 - 0x2C0]; s32 x2D8; } X_006F45A8;
typedef struct { u8 pad[0x2EF4]; X_006F45A8 *x2EF4; u8 pad2[0x2F18 - 0x2EF8]; s32 x2F18; } P_006F45A8;
#include "pal/profile_001721E0.h"

/* Takes a hero out of the vehicle seat he holds: clears the driver or passenger pointer
   according to the seat state and, when the next player number matches D_001721F0, changes three
   vehicle flags, then clears the hero's vehicle and seat state. From rac3-decomp's func_L39_006683F8. */
void vehicle_release_hero(P_006F45A8 *hero, s32 next_player) {
    X_006F45A8 *vehicle;
    s32 seat_state;
    next_player = next_player + 1;
    if (next_player >= 10) next_player = 0;
    vehicle = hero->x2EF4;
    if (vehicle == 0) return;
    seat_state = hero->x2F18;
    if (seat_state == 5 || seat_state == 3) {
        vehicle->x2B8 = 0;
        if (D_001721E0.f10 == next_player) {
            hero->x2EF4->x2D8 |= 4;
            hero->x2EF4->x2D8 |= 2;
            hero->x2EF4->x2D8 &= 0xFFFFFFDF;
        }
    } else if (seat_state == 6 || seat_state == 4) {
        vehicle->x2BC = 0;
    }
    hero->x2EF4 = 0;
    hero->x2F18 = 0;
}
