/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00405CF8(s32 offset, s32 count, s32 *excluded);

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

s32 func_00409540(s32 address, s32 end, s32 base, s32 count, s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_00405CF8(address - base, count, excluded) > 0) {
            *(u32 *)address = rotateRight13(*(u32 *)address ^ 0x09F8ED17);
        }
    }
    return 0;
}
