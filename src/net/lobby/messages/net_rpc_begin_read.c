/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 start; s32 end; s32 position; s32 fC; s32 status; } StreamCursor;
typedef struct { StreamCursor st; StreamCursor save; u8 f28; char _p29[0x23]; } RpcMessage;
extern void *libc_memset(void *, s32, u32);
extern void dme_stream_cursor_init(RpcMessage *, u8 *, u8 *);
extern s32 net_rpc_header_serialize(s32, RpcMessage *, RpcMessage *);
/* Sets up a read stream over a received packet and parses its header. */
s32 net_rpc_begin_read(RpcMessage *rpc, u8 *packet) {
    if (rpc == 0) {
        return -0x15;
    }
    if (packet == 0) {
        return -0x15;
    }
    libc_memset(rpc, 0, sizeof(RpcMessage));
    dme_stream_cursor_init(rpc, packet, packet + sizeof(RpcMessage));
    rpc->save = rpc->st;
    return net_rpc_header_serialize(2, rpc, rpc);
}
