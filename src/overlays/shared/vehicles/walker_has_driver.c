#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0x2B8];
    u32 driver;
} Inner;

typedef struct Outer {
    char pad0[0x2E0];
    Inner *vehicle;
} Outer;

/* Returns true when the walker has a driver. */
s32 walker_has_driver(void *moby, Outer *vars) {
    return vars->vehicle->driver != 0;
}
