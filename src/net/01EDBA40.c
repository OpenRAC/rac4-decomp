/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 (*D_001995E8[])();
extern s32 func_01EDB798(void *, void *);

/* Builds a request block in a stack buffer sized by a registered callback and hands it to func_01EDB798. */
s32 func_01EDBA40(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *buf;
    s32 ret;
    s32 (*fn)();

    ret = -0x15;
    if (arg0 != 0 && arg1 < 0) {
        fn = D_001995E8[7];
        buf = __builtin_alloca(fn(0));
        D_001995E8[1](buf, fn(0));
        *(s32 *)(buf + 0x34) = *(s32 *)(arg0 + 0x10);
        *(s32 *)(buf + 0x38) = *(s32 *)(arg0 + 0x14);
        *(s32 *)(buf + 0x44) = arg2;
        *(s32 *)(buf + 0x3C) = arg1;
        *(s32 *)(buf + 0x40) = arg1;
        *(s32 *)(buf + 0x48) = arg3;
        *(u8 *)(buf + 0x30) = 4;
        ret = func_01EDB798(buf, arg0);
    }
    return ret;
}
