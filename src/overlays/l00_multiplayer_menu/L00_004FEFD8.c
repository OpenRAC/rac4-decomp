/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C31D8 (L39); names from relocations vs retail. */
#include "common.h"


extern s32 func_L00_00500CE0();

s32 func_L00_004FEFD8(u8 *arg0) {
    s32 ret = 0;

    if (*(s32 *)(*(u8 **)(arg0 + 0x54) + 0x114) != 0) {
        u8 *p = *(u8 **)(arg0 + 0x54);
        if (*(s32 *)(p + 0x8C) == 0 && *(s32 *)(p + 0xA4) == 0 && !(func_L00_00500CE0() & 0x3000)) {
            *(s32 *)(arg0 + 0x30) = 0x3004;
            ret = 1;
            *(s32 *)(*(u8 **)(arg0 + 0x54) + 0x114) = 0;
            *(s32 *)(*(u8 **)(arg0 + 0x54) + 0x11C) += 1;
            *(s32 *)(*(u8 **)(arg0 + 0x54) + 0x118) += 1;
        }
    }
    return ret;
}
