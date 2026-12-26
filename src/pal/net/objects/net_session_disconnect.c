/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "net_session_shutdown.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

struct Type2;

typedef struct {
    u8 pad00[0x1C];
    struct Type2 *f1C;
    u8 pad20[0x4C];
    u8 f6C[0x18];
} SessionPeer;

typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0C[0x88];
    SessionPeer *peers[2];
    SessionPeer *active;
} Session;

extern s32 net_link_send_command(s32 peer, void *data, s32 size, s32 kind);
extern s32 dme_ring_used_bytes(void *buffer, s32 *out);
extern s32 net_session_grow_packet_buffer(u32 size);
extern s32 dme_ring_peek(u8 *buffer, void *source, u32 size);
extern s32 net_link_send_all(s32 peer, s32 buffer, s32 size, u32 timeout);
extern void rt_socket_close(struct Type2 *peer);
extern s32 net_link_scratch_buffer[];

/* Drain the active connection, notify it, then close both peer slots. */
void net_session_disconnect(u32 index, s32 reason)
{
    u8 reasonByte;
    s32 pending;
    Session *session = (Session *)net_session_get(index);
    s32 state;
    SessionPeer *peer;
    SessionPeer **slot;
    u32 i;

    if (session == NULL)
        return;
    state = session->state;
    if (state == 1)
        return;
    peer = session->active;
    if (peer != NULL) {
        if (state == 8) {
            u8 *buffer = peer->f6C;
            pending = 0;
            dme_ring_used_bytes(buffer, &pending);
            if (pending != 0) {
                net_session_grow_packet_buffer(pending);
                if (dme_ring_peek((u8 *)net_link_scratch_buffer[0], buffer, pending) == 0) {
                    net_link_send_all((s32)peer, net_link_scratch_buffer[0], pending, 10000);
                    if (dme_ring_used_bytes(buffer, &pending) == 0 && pending != 0) {
                        net_session_grow_packet_buffer(pending);
                        if (dme_ring_peek((u8 *)net_link_scratch_buffer[0], buffer, pending) == 0)
                            net_link_send_all((s32)peer, net_link_scratch_buffer[0], pending, 10000);
                    }
                }
            }
        }
        reasonByte = reason;
        session->state = 9;
        net_link_send_command((s32)peer, &reasonByte, 1, 0x20);
    }
    session->state = 10;
    i = 0;
    slot = session->peers;
    do {
        peer = *slot++;
        if (peer != NULL)
            rt_socket_close(peer->f1C);
        ++i;
    } while (i < 2);
    session->state = 1;
}
