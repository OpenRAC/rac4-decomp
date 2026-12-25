#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 1 waiting. */
s32 func_L01_004CA6E0(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
