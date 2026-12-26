/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_memset(void *, s32, s32);
extern s32 dme_send_server_message(s32, void *, void *, void *);

typedef struct {
    char _p0[0x404];
    s32 local_client;
    char _p408[0x58];
    s32 client_limit;
    char _p464[0x10];
    s32 transport_handle;
} Sess;

typedef struct {
    char _p0[0x14];
    s32 (*get_local_id)(s32, u16 *);
} Api;
extern Api *net_transport_api;

typedef struct {
    u16 v0;
    u16 _p2;
    s32 client_index;
    u8 _p8[8];
    u8 zero;
    u8 status;
    u8 _pad[0xE];
} Hdr;

typedef struct {
    s32 f0;
    s32 target_member;
    char _p8[0x24];
    s32 client_limit;
} Msg;

typedef struct {
    void *base;
    u32 len;
} Iov;

typedef struct {
    Iov iov[8];
    s32 total;
    s32 n;
} Parts;

/* Sends an 8-byte hello (local transport id and client index) to transport member `member_id`; `is_reply`
   nonzero marks it as a reply. Returns the send result. */
s32 net_media_send_hello(Sess *conn, u16 member_id, s32 is_reply) {
    Hdr message;
    Msg msg;
    Parts parts;

    net_transport_api->get_local_id(conn->transport_handle, &message.v0);
    message.client_index = conn->local_client;
    message.zero = 0;
    { u8 st = is_reply ? 0x1D : 0x1C; message.status = st; }
    parts.n = 0;
    parts.total = 0;
    parts.iov[parts.n].base = &message;
    parts.iov[parts.n].len = 8;
    parts.total += 8;
    parts.n += 1;
    if (parts.n < 8) {
        parts.iov[parts.n].base = &message.zero;
        parts.iov[parts.n].len = 2;
        parts.total += 2;
        parts.n += 1;
    }
    libc_memset(&msg, 0, 0x30);
    msg.target_member = member_id;
    msg.client_limit = conn->client_limit;
    return dme_send_server_message(0x50, conn, &msg, &parts);
}
