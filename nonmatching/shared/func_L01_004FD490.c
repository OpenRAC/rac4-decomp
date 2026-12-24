/* Not matching yet: SIZE ours 60 / disc 76 (tools/try_func.py func_L01_004FD490 --diff). Not part of the build. */
#include "common.h"
/* Count the occupied bits in the low six positions of the object's mask. */
s32 func_L01_004FD490(u8 *object)
{
    u8 *state = *(u8 **)(object + 0xAC);
    s32 count = 0;
    s32 i;
    u32 mask = state[0x225];

    for (i = 0; i < 6; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    return count;
}
