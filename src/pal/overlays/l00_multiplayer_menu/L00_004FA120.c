/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0051E698(s32 offset, s32 count, const s32 *excluded);

/* Rotate each word right unless its byte offset is excluded. */
s32 func_L00_004FA120(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E698(address - base, count, excluded) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

s32 func_L00_004FA1E0(s32 address, s32 end, s32 base, s32 count, const s32 *excluded)
{
    for (; address < end; address += 4) {
        if (func_L00_0051E698(address - base, count, excluded) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 8) & 0xFFFFFF) | (((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
