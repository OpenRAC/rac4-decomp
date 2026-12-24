/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00506F90. */
#include "common.h"

extern s32 func_004074A8(void *, void *, void *, u8 *, u32 *, u8 *, u32, s32);
s32 func_004074F8__pal(void *, void *, void *);

s32 func_00406F78__pal(u8 *arg0, u8 *buf, u32 *outlen, u32 max, s32 arg4, s32 arg5, s32 arg6) {
    u32 len;
    u32 pad;
    u32 n;
    u32 i;
    s32 r;

    switch (*(u32 *)(arg0 + 0x64)) {
    case 0:
        if (*(s32 *)(arg0 + 0x6C) != 0) {
            return 0x20D;
        }
        *outlen = 0;
        break;
    case 1:
        if (*(u32 *)(arg0 + 0x6C) != *(u32 *)(arg0 + 0x74)) {
            return 0x20D;
        }
        if (max < *(u32 *)(arg0 + 0x6C)) {
            return 0x218;
        }
        r = func_004074A8(arg0 + 0x10, *(void **)(arg0 + 0x48), *(void **)(arg0 + 0x58), buf, outlen,
                              *(u8 **)(arg0 + 0x70), *(u32 *)(arg0 + 0x6C), arg5);
        if (r != 0) {
            return r;
        }
        len = *outlen;
        pad = buf[len - 1];
        if (pad == 0 || (n = *(u32 *)(arg0 + 0x74)) < pad) {
            return 0x20C;
        }
        for (i = n - pad; i < n; ) {
            if (buf[i++] != pad) {
                return 0x20C;
            }
        }
        *outlen = len - pad;
        *(s32 *)(arg0 + 0x6C) = 0;
        break;
    case 2:
        *outlen = 0;
        break;
    default:
        return 0x217;
    }
    if ((r = func_004074F8__pal(arg0 + 0x10, *(void **)(arg0 + 0x48), *(void **)(arg0 + 0x58))) != 0) {
        return r;
    }
    return 0;
}
