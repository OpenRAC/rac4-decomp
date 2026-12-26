/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; u8 pad8[0x10]; s32 port; } Peer;
typedef struct { s32 f0; s32 state; s32 type; u8 padC[0x98 - 0xC]; Peer *peer; } Session;

extern void rt_address_parse(void *, void *);
extern void dme_read_le16(void *, void *);
extern s32 net_session_send_peer_address(Session *, Peer *);

/* Takes the peer's address and port from a reply and opens the connection to it. Returns 0 on success, 0xCB20 for a bad reply. */
s32 net_session_handle_redirect(Session *session, s32 type, u8 *data, u32 len) {
    s32 state;
    Peer *peer;
    u32 port;
    s32 r;
    u32 off;
    u8 *next;

    state = session->state;
    if (state != 1) {
        return 0xCB20;
    }
    peer = session->peer;
    if (peer == 0) {
        return 3;
    }
    off = 0;
    if (len < off + 0x10) {
        return 0xCB20;
    }
    rt_address_parse((u8 *)peer + 0x10, data);
    off += 0x10;
    next = data + off;
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    dme_read_le16(next, &port);
    peer->port = (u16)port;
    if ((u16)port == 0) {
        return 0xCB20;
    }
    peer->f4 = state;
    r = net_session_send_peer_address(session, peer);
    if (r != 0) {
        return r;
    }
    session->type = 6;
    return 0;
}
