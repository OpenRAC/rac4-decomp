#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x30C];
    s32 team;
} Type1;

/* Returns 1 when the vehicle's team is the given one and is not 10 (no team), else 0. */
s64 vehicle_is_on_team(Type1 *vehicle, s32 team) {
    s32 v;
    s64 result = 0;

    if (vehicle->team != 10) {
        v = (vehicle->team ^ team) == 0;
        result = v;
    }
    return result;
}
