#include "common.h"

s32 func_004C7F50(const u8 *flags, s32 mode)
{
    if (flags[0]) return 30027;
    if (mode) return 30062;
    if (flags[2]) return 30022;
    if (flags[1]) return 30026;
    return 0;
}
