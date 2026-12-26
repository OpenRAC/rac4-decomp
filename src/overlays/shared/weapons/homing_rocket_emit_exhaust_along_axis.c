#include "common.h"
#include "names/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern void *homing_rocket_spawn_exhaust(u8 *object, Quadword unused, Quadword position);

/* Calls `homing_rocket_spawn_exhaust` with the quadword at +0xC0 of the object (its first axis) and the
   given position, and returns its result. */
void *homing_rocket_emit_exhaust_along_axis(u8 *moby, const Quadword *position)
{
    return homing_rocket_spawn_exhaust(moby, *(const Quadword *)(moby + 0xC0), *position);
}
