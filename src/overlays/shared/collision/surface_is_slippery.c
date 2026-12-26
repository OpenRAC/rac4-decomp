#include "common.h"
#include "names/levels.h"

/* Returns 1 for surface types 5, 6, 8 and 12. */
s32 surface_is_slippery(s32 surface)
{
    switch (surface) {
    case 5:
    case 6:
    case 8:
    case 0xC:
        return 1;
    default:
        return 0;
    }
}
