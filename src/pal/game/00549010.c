#include "common.h"

extern void *func_00548D28(s32 index, s32 mode);

/* Skip index 1 and test the flag in the selected record. */
s32 func_00549010(s32 index)
{
    const s8 *record;

    if (index == 1) {
        return 0;
    }
    record = func_00548D28(index, 0);
    if (record[0x2C] != 0) {
        return 0;
    }
    return 1;
}
