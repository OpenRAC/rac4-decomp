#include "common.h"
#include "names/game.h"

/* Returns the first byte of the state cache, nonzero while it is active. */
u8 gs_state_cache_is_active(void *cache) {
    return *(u8 *)((u8 *)cache + 0);
}
