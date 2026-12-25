/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EDB438(u32 arg0);
extern s32 func_01EDB798(void *arg0, void *arg1);

/* Marks the packet as kind 1 with a new sequence id and sends it. */
s32 func_01EDB908(void *rpc, void *dest) {
    if (rpc == NULL) {
        return -0x15;
    }
    if (dest == NULL) {
        return -0x15;
    }
    *(s32 *)((u8 *)rpc + 0x34) = func_01EDB438(-1);
    *(s32 *)((u8 *)rpc + 0x38) = *(s32 *)((u8 *)dest + 0x14);
    *(u8 *)((u8 *)rpc + 0x30) = 1;
    return func_01EDB798(rpc, dest);
}
