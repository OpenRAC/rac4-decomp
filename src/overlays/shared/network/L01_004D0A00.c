#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the crank has a pending event of kind 1, the grab event. */
s32 func_L01_004D0A00(s32 crank) {
    return moby_guber_event_find(crank, 1, 0) != 0;
}
