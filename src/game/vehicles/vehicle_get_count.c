#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 vehicle_count;

/* Returns the word at `vehicle_count`. */
s32 vehicle_get_count(void) {
    return vehicle_count;
}
