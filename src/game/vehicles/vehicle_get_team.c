#include "common.h"
#include "names/game.h"

/* Returns the vehicle's team, the word at +0x30C. */
s32 vehicle_get_team(void *vehicle) {
    return *(s32 *)((u8 *)vehicle + 780);
}
