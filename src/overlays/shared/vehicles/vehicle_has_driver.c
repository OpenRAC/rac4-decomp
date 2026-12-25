#include "common.h"
#include "names/levels.h"

// True when pvar+0x170 points at an object whose +0x2B8 is set.

typedef struct Type3 {
    char _p0[0x2B8];
    s32 driver;
} Type3;

typedef struct Type2 {
    char _p0[0x170];
    Type3 *body;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Returns 1 when the vehicle has a driver. */
s32 vehicle_has_driver(Type1 *moby) {
    return moby->vars->body->driver != 0;
}
