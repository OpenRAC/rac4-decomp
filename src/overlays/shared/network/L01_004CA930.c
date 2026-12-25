#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_new();

/* Creates a network event of kind 9 for the moby and returns it. */
s32 func_L01_004CA930(s32 moby) {
    return moby_guber_event_new(moby, 9, 0, 250);
}
