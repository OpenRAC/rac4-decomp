#include "common.h"
#include "names/levels.h"

typedef struct WalkerVars {
    char pad0[0x2E0];
    char *vehicle;
} WalkerVars;

typedef struct Outer {
    char pad0[0xAC];
    WalkerVars *inner;
} Outer;

/* Returns the address of the vector at +0x250 of the vehicle state, probably its velocity. */
void *walker_get_velocity(Outer *moby) {
    return moby->inner->vehicle + 0x250;
}
