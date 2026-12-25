#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 2 waiting. */
s32 func_L01_004CA708(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
