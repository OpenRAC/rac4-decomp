#include "common.h"
#include "names/levels.h"

void moby_set_state_level(void *, s32, s32);

// Move the object to state 7 (-1).
void vehicle_wreck_start_fade(void *object) {
    moby_set_state_level(object, 7, -1);
}
