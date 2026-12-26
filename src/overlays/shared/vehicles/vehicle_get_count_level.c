#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 vehicle_state_count;

/* Returns the number of 0x340-byte objects allocated so far. */
s32 vehicle_get_count_level(void) {
    return vehicle_state_count;
}
