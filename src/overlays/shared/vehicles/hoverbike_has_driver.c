#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0x2B8];
    u32 hero;
} Inner;

typedef struct Outer {
    char pad0[0x170];
    Inner *vehicle;
} Outer;

/* Returns whether the hoverbike has a rider. */
s32 hoverbike_has_driver(void *arg0, Outer *vars) {
    return vars->vehicle->hero != 0;
}
