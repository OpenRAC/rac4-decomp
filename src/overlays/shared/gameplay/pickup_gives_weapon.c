#include "common.h"
#include "names/levels.h"

// True when pvar+0xEC is set (not -1).

typedef struct PickupPvars {
    char _p0[0xEC];
    s32 weapon_id;
} PickupPvars;

typedef struct Moby {
    char _p0[0xAC];
    PickupPvars *pvars;
} Moby;

/* Returns 1 when the pickup's pvars hold a weapon id (+0xEC is not -1). */
s32 pickup_gives_weapon(Moby *pickup) {
    return pickup->pvars->weapon_id != -1;
}
