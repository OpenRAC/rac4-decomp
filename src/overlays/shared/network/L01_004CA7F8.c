#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find();

/* Returns whether the moby has a network event of kind 7 waiting. */
s32 func_L01_004CA7F8(s32 moby) {
    return moby_guber_event_find(moby, 7, 0) != 0;
}
