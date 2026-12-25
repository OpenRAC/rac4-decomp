/* cflags: @ee32-040921 -O2 -G0 */
#include "net_transfer_record.h"

typedef struct {
    u8 pad00[8];
    s32 f8;
    u8 pad0C[0x40];
    s32 f4C;
    s32 f50;
    NetTransferQueue f54;
    NetTransferQueue f6C;
    u8 pad84[0x2E0 - 0x84];
} NetTransferPair;

extern s32 func_01EA9550(s32 *, s64);
extern s32 func_01EA6C60(NetTransferQueue *, s64, s32);

// Allocate the context and its two circular buffers; free everything and return 0 when a step fails.
s32 func_01EC4D48__pal(s32 arg0, s32 arg1, s32 arg2) {
    s32 handle = 0;

    while (1) {
        func_01EA9550(&handle, sizeof(NetTransferPair));
        if (handle == 0) {
            break;
        }
        ((NetTransferPair *)handle)->f8 = arg0;
        if (func_01EA6C60(&((NetTransferPair *)handle)->f6C, arg1, 0) != 0) {
            break;
        }
        ((NetTransferPair *)handle)->f4C = arg1;
        if (func_01EA6C60(&((NetTransferPair *)handle)->f54, arg2, 0) != 0) {
            break;
        }
        ((NetTransferPair *)handle)->f50 = arg2;
        return handle;
    }
    func_01EC4DF0(handle);
    return 0;
}
