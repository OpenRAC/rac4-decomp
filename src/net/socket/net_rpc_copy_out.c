/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);

/* Copies size bytes from the packet at word_index to dst, within the client buffer capacity.
   Returns 0, or -0x21F when they do not fit; a null dst is ignored. */
s32 net_rpc_copy_out(void *client, u8 *dst, s32 packet, s32 word_index, s32 size) {
    s32 capacity = *(s32 *)((u8 *)client + 0x30) - word_index * 4;

    if (dst == 0) {
        return 0;
    }
    if (size < 0 || capacity < size) {
        return -0x21F;
    }
    libc_memcpy(dst, (u8 *)(word_index * 4 + packet), size);
    return 0;
}
