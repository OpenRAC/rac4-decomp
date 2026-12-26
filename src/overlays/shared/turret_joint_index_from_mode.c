#include "common.h"
#include "names/levels.h"

/* Maps a mode to a value: 0 to 0, 1 to 2, 2 to 3, anything else to -1. */
s32 turret_joint_index_from_mode(s32 mode)
{
    switch (mode) {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 3;
    default:
        return -1;
    }
}
