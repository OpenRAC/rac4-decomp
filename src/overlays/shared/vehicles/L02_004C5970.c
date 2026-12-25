#include "common.h"

/* Returns 1 for surface types 1, 0xB and 0xD, probably hazards: touching one marks the hoverbike
   as lost and the ground probes ignore it. */
s32 func_L02_004C5970(s32 kind)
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
