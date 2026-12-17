/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_0051E198(s32, s32, s32 *);

s32 func_L00_004F93B8(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (func_L00_0051E198(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}
