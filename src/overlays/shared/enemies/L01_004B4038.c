#include "common.h"
#include "names/levels.h"

s32 route_trooper_die();

/* Calls `route_trooper_die` on the moby with 0. */
s32 func_L01_004B4038(s32 moby) {
    return route_trooper_die(moby, 0);
}
