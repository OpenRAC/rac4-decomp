#include "common.h"
#include "names/levels.h"

s32 drone_destroy();

/* Destroys a drone, passing 0 as the second argument of drone_destroy. */
s32 drone_destroy_default(s32 drone) {
    return drone_destroy(drone, 0);
}
