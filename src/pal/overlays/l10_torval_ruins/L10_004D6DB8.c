/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

/* Returns 1 when the byte at pvars +0x3F8 is 0 and the moby is in state 1, else 0. */
s64 func_L10_004D6DB8(void *moby)
{
    s64 result = 0;
    if ((*((u8 *) (((u8 *) (*((void **) (((u8 *) moby) + 0xAC)))) + 1016))) == 0) {
        int in_state_1 = (*((u8 *) (((u8 *) moby) + 0x20))) == 1;
        result = in_state_1;
    }
    return result;
}
