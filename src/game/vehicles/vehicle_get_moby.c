#include "common.h"
#include "names/game.h"

/* Returns the vehicle's moby, the word at +0x2B0. */
s32 vehicle_get_moby(void *vehicle) {
    return *(s32 *)((u8 *)vehicle + 688);
}
