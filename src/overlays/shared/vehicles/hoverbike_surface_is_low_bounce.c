#include "common.h"
#include "names/levels.h"

/* Returns 1 for surface types 5, 6, 8 and 0xC, which the hoverbike barely bounces off and cannot
   jump from. */
s32 hoverbike_surface_is_low_bounce(s32 kind)
{
    switch (kind) {
    case 5:
    case 6:
    case 8:
    case 0xC:
        return 1;
    default:
        return 0;
    }
}
