/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x30];
    s32 buffer_capacity;
} RpcClient;
extern void libc_memcpy(u8 *, u8 *, s32);

/* Copies size bytes from src into the packet at word_index, within the client buffer capacity.
   Returns 0, or -0x21F when they do not fit; a null src is ignored. */
s32 net_rpc_copy_in(RpcClient *client, s32 packet, s32 word_index, u8 *src, s32 size) {
    s32 capacity = client->buffer_capacity - word_index * 4;

    if (src == 0) {
        return 0;
    }
    if (size < 0 || capacity < size) {
        return -0x21F;
    }
    libc_memcpy((u8 *)(word_index * 4 + packet), src, size);
    return 0;
}
