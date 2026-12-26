#include "common.h"
#include "names/game.h"

/* Returns 1 for some of the kinds 1 to 13, else 0. */
s32 collision_surface_is_unstandable(s32 kind)
{
    switch (kind) {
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
    }
    return 0;
}
