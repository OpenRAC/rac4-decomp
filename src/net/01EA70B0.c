/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

s32 func_01EA70F8(NetTransferQueue *, s32, s32);

s32 func_01EA70B0(NetTransferQueue *arg0, s32 arg1) {
    if (arg0 == NULL) {
        return 2;
    }
    if (arg1 != 0 && arg0->f14 == 0) {
        return 0xC9;
    }
    return func_01EA70F8(arg0, arg1, arg0->f14);
}
