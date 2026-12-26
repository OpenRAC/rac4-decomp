#include "common.h"
#include "names/game.h"

typedef struct { u8 pad00[0x67]; u8 state; } Moby;
typedef struct { u8 pad00[0x2B0]; Moby *moby; } Vehicle;
typedef struct { u8 pad00[0x2EF4]; Vehicle *vehicle; } Hero;

/* Returns 1 when the hero's vehicle moby is in state 7, 8 or 10, which mark a vehicle that is
   wrecked or gone; 0 without a vehicle. */
s32 hero_vehicle_is_wrecked(Hero *hero)
{
    s32 state;
    if (hero->vehicle == NULL) {
        return 0;
    }
    state = hero->vehicle->moby->state;
    if ((u32)(state - 7) < 2 || state == 10) {
        return 1;
    }
    return 0;
}
