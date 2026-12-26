/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 start; s32 end; s32 position; s32 fC; s32 status; } StreamCursor;
typedef struct { StreamCursor st; StreamCursor save; u8 f28; char _p29[0x23]; } RpcMessage;
extern void *libc_memset(void *, s32, u32);
extern void dme_stream_cursor_init(RpcMessage *, u8 *, u8 *);
/* Sets up a write stream over a buffer, leaving room for the header. Returns 0 or -21. */
s32 net_rpc_begin_write(RpcMessage *rpc, u32 size) {
    u32 n = size - sizeof(RpcMessage);
    u8 *p;
    if (rpc == 0) {
        return -0x15;
    }
    if (size < sizeof(RpcMessage)) {
        return -0x15;
    }
    libc_memset(rpc, 0, sizeof(RpcMessage));
    p = (u8 *)(rpc + 1);
    dme_stream_cursor_init(rpc, p, p + n);
    rpc->st.position += sizeof(RpcMessage);
    rpc->save = rpc->st;
    rpc->f28 = 1;
    return 0;
}
