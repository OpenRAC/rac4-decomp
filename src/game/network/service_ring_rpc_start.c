#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 ring_rpc_initialize(s32);

/* Calls `ring_rpc_initialize` with 0 and returns 1. */
s32 service_ring_rpc_start(void) {
    ring_rpc_initialize(0);
    return 1;
}
