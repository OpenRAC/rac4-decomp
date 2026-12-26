#include "common.h"
#include "names/levels.h"

/* Returns whether the turret has an owner moby. */
s32 turret_has_owner(s32 unused, u8 *vars) {
    return *(s32 *)(vars + 0x254) != 0;
}
