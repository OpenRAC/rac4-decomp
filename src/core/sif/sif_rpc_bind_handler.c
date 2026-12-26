/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0x14]; s32 packet_address; u8 pad18[4]; s32 client; s32 server_number; } BindRequestPacket;
typedef struct { u8 pad[0x14]; s32 packet_address; u8 pad18[4]; s32 client; s32 answered_command; s32 server; s32 server_buffer; } BindReplyPacket;
typedef struct RpcServerRecord { s32 x0; s32 x4; s32 x8; u8 pad[0x2C]; struct RpcServerRecord *next; } RpcServerRecord;
extern BindReplyPacket *sif_rpc_get_fpacket(void *);
extern RpcServerRecord *sif_rpc_search_svdata(s32, void *);
extern s32 isceSifSendCmd(s32, void *, s32, s32, s32, s32);
extern s32 sif_rpc_retry_bind_reply(s32, s32, s32, void *);
extern s32 i_set_alarm(s32, s32 (*)(s32, s32, s32, void *), void *);

/* from rac3-decomp's func_00122560 */
void sif_rpc_bind_handler(BindRequestPacket *req, void *data) {
    BindReplyPacket *k;
    RpcServerRecord *srv;
    k = sif_rpc_get_fpacket(data);
    {
        s32 b = req->packet_address;
        s32 a = req->client;
        k->client = a;
        k->packet_address = b;
    }
    k->answered_command = 0x80000009;
    srv = sif_rpc_search_svdata(req->server_number, data);
    if (srv == 0) {
        k->server = 0;
        k->server_buffer = 0;
    } else {
        k->server = (s32)srv;
        k->server_buffer = srv->x8;
    }
    if (isceSifSendCmd(0x80000008, k, 0x40, 0, 0, 0) == 0) {
        i_set_alarm(0x800, sif_rpc_retry_bind_reply, k);
    }
}
