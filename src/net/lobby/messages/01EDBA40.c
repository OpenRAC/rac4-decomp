/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 (*D_001995E8[])();
extern s32 func_01EDB798(void *, void *);

/* Builds a kind 4 packet carrying a negative error code and two more words for a received call
   and sends it back. Returns -21 when the code is not negative. */
/* Builds a request block in a stack buffer sized by a registered callback and hands it to func_01EDB798. */
s32 func_01EDBA40(u8 *call, s32 error, s32 arg2, s32 arg3) {
    u8 *rpc;
    s32 ret;
    s32 (*fn)();

    ret = -0x15;
    if (call != 0 && error < 0) {
        fn = D_001995E8[7];
        rpc = __builtin_alloca(fn(0));
        D_001995E8[1](rpc, fn(0));
        *(s32 *)(rpc + 0x34) = *(s32 *)(call + 0x10);
        *(s32 *)(rpc + 0x38) = *(s32 *)(call + 0x14);
        *(s32 *)(rpc + 0x44) = arg2;
        *(s32 *)(rpc + 0x3C) = error;
        *(s32 *)(rpc + 0x40) = error;
        *(s32 *)(rpc + 0x48) = arg3;
        *(u8 *)(rpc + 0x30) = 4;
        ret = func_01EDB798(rpc, call);
    }
    return ret;
}
