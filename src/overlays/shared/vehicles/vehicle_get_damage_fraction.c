#include "common.h"
#include "names/levels.h"
/* Returns the fraction of health the vehicle has lost, from 0 to 1. */
f32 vehicle_get_damage_fraction(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    return 1.0f - ((*(f32 *)((u8 *)(vars) + 0x50)) / (f32) (*(s32 *)((u8 *)(vars) + 0x54)));
}
