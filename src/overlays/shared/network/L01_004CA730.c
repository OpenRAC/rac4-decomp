#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 3 waiting. */
s32 func_L01_004CA730(s32 moby) {
    return moby_guber_event_find(moby, 3, 0) != 0;
}
