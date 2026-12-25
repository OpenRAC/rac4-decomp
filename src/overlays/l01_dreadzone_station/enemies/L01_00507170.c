#include "common.h"
/* Returns 0.0, 0.25, 0.5 or 0.75 for phase 1 to 4 (the byte at +0x69) and 0.0 otherwise. */
f32 func_L01_00507170(const u8 *moby)
{
    if (moby[0x69] == 1)
        return 0.0f;
    if (moby[0x69] == 2)
        return 0.25f;
    if (moby[0x69] == 3)
        return 0.5f;
    if (moby[0x69] == 4)
        return 0.75f;
    return 0.0f;
}
