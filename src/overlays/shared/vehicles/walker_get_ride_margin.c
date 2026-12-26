#include "common.h"
#include "names/levels.h"

/* Returns 3.5 minus the float at +0x18 of the legs data, the ride height offset. */
f32 walker_get_ride_margin(void *unused, void *legs) {
    return 3.5f - *(f32*)((u8*)legs + 0x18);
}
