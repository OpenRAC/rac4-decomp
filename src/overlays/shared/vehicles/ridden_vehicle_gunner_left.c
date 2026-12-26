#include "common.h"
#include "names/levels.h"

/* Returns true when the data byte at +0x33C is not 0x40 and the gunner seat is empty. */
s32 ridden_vehicle_gunner_left(void *moby, const u8 *vars)
{
    const u8 *vehicle;
    if (vars[0x33C] == 0x40)
        return 0;
    vehicle = *(const u8 *const *)(vars + 0x2E0);
    return *(const u32 *)(vehicle + 0x2BC) == 0;
}
