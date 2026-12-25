/* cflags: @ee32-040921 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/net.h"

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

extern s32 dme_heap_calloc(s32 *, s64);
extern s32 dme_ring_init(NetTransferQueue *, s64, s32);

// Allocate the context and its two circular buffers; free everything and return 0 when a step fails.
s32 func_01EC4D48__pal(s32 arg0, s32 arg1, s32 arg2) {
    s32 handle = 0;

    while (1) {
        dme_heap_calloc(&handle, sizeof(NetTransferPair));
        if (handle == 0) {
            break;
        }
        ((NetTransferPair *)handle)->f8 = arg0;
        if (dme_ring_init(&((NetTransferPair *)handle)->f6C, arg1, 0) != 0) {
            break;
        }
        ((NetTransferPair *)handle)->f4C = arg1;
        if (dme_ring_init(&((NetTransferPair *)handle)->f54, arg2, 0) != 0) {
            break;
        }
        ((NetTransferPair *)handle)->f50 = arg2;
        return handle;
    }
    net_link_destroy(handle);
    return 0;
}
