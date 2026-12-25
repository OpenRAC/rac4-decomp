#include "common.h"

extern void func_L00_00601788(void);
extern s32 D_00222700;

/* Clears the low flag bit of record number index and refreshes; returns 1 only when the bit was
   set. */
s32 func_L06_00565628(u16 index)
{
    s32 result;
    s32 record;

    if (!D_00222700)
        return 0;
    result = 0;
    if (*(s32 *)(D_00222700 + 12308) >= (s64)index) {
        record = *(u32 *)(D_00222700 + 12312) + 32 * index;
        if (((*(u8 *)(record + 2) ^ 1) & 1) != 0) {
            return 0;
        } else {
            *(u16 *)(record + 2) &= ~1u;
            func_L00_00601788();
            return 1;
        }
    }
    return result;
}
