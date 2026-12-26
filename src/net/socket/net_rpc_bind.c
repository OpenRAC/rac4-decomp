/* cflags: @ee296 -O2 -G0 -falign-loops=5 -fno-strength-reduce */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 ring_rpc_bind(void *a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
/* Binds the client to RPC service 0x80001201, retrying after a short spin until the server
   answers. The buffer size must be 64-byte aligned and at least 0x100. Returns 0, -0x21F or
   -0x21C. */
s32 net_rpc_bind(void *client, s32 buffer_size, s32 a2, s32 a3)
{
    s32 r;
    s32 i;
    s32 end;
    if (buffer_size < 0x100) return -0x21F;
    if (buffer_size != ((buffer_size + 0x3F) & ~0x3F)) return -0x21F;
    goto call;
retry:
    end = -1;
    i = 0xFFFF;
    do { i -= 4; } while (i != end);
call:
    r = ring_rpc_bind(client, 0x80001201, 0, buffer_size, a2, a3);
    if (r >= 0) {
        if (*(s32 *)((u8 *)client + 0x24) == 0) goto retry;
        return 0;
    }
    return -0x21C;
}
