#include "common.h"
#include "names/levels.h"

/* Returns 1 for surface types 1, 0xB and 0xD, probably hazards: touching one marks the hoverbike
   as lost and the ground probes ignore it. */
s32 hoverbike_surface_is_hazard(s32 kind)
{
    switch (kind) {
    case 1:
    case 0xB:
    case 0xD:
        return 1;
    default:
        return 0;
    }
}
