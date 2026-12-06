/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct C_004C8568 C_004C8568;
extern s32 func_L00_00505F80(C_004C8568 *, s32);

/* C adapted from rac3-decomp func_L39_004EAED8 */
// Sends a length-prefixed packet header when the state matches, then advances the menu state.
s32 func_L00_00526CD8(u8 *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p;
    u8 *f54;
    s32 i;
    u64 r;

    if (*(s32 *)(self + 0x30) == arg1) {
        f54 = *(u8 **)(self + 0x54);
        p = *(u8 **)(*(u8 **)(self + 0x3C) + 4);
        i = (*(s32 (**)(u8 *, s32, s32, s32, s32, u8 *))(*(u8 **)(*(u8 **)(self + 8) + 0x54) + 0x14))(
            self, *(s32 *)(f54 + 0xF8), *(s32 *)(f54 + 0xFC), arg3, arg4, p + 4);
        if (i == 0) {
            return -1;
        }
        r = i;
        *p++ = 0x14;
        p[0] = (u8)((r >> 16) & 0xFF);
        p[1] = (u8)((r >> 8) & 0xFF);
        p[2] = (u8)(r & 0xFF);
        *(s32 *)(self + 0x40) = (s32)r + 4;
        *(s32 *)(self + 0x30) = arg2;
        *(s32 *)(self + 0x44) = 0;
    }
    return func_L00_00505F80((C_004C8568 *)self, 0x16);
}
