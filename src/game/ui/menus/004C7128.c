#include "common.h"

/* Returns the text number of an entry's icon from its three flags and the mode, or 0 for none. */
s32 func_004C7128(const u8 *flags, s32 mode)
{
    if (flags[0]) {
        return 30027;
    }
    if (mode) {
        return 30062;
    }
    if (flags[2]) {
        return 30022;
    }
    if (flags[1]) {
        return 30026;
    }
    return 0;
}
