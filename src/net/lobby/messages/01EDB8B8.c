/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_01EDB798(void *arg0, void *arg1);

/* Marks the packet as kind 3, answering the sequence id of the received call, and sends it. */
s32 func_01EDB8B8(void *rpc, void *call) {
    if (rpc == NULL) {
        return -0x15;
    }
    if (call == NULL) {
        return -0x15;
    }
    *(s32 *)((u8 *)rpc + 0x34) = *(s32 *)((u8 *)call + 0x10);
    *(s32 *)((u8 *)rpc + 0x38) = *(s32 *)((u8 *)call + 0x14);
    *(u8 *)((u8 *)rpc + 0x30) = 3;
    return func_01EDB798(rpc, call);
}
