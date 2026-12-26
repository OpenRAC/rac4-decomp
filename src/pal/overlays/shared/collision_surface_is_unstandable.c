#include "common.h"
#include "names/pal/levels.h"

s32 collision_surface_is_unstandable(s32 state)
{
    switch (state) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
    case 12:
    case 13:
        return 1;
    default:
        return 0;
    }
}
