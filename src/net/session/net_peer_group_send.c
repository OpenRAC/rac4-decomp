/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/net_peers.h"
#include "names/net.h"

typedef struct { s32 state; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 uses_broadcast; u8 pad1C[0x50 - 0x1C]; } NetPeerSlot;
typedef struct {
    s32 endpoint;
    u8 pad4[0x184 - 4];
    NetPeerSlot *peers;
    u8 pad188[0x190 - 0x188];
    NetPeerSlot **send_list;
    u8 pad194[0x19C - 0x194];
    u16 capacity;
    u8 pad19E[0x1BC - 0x19E];
    s32 use_broadcast;
} NetPeerGroup;
extern s32 net_session_send_to_peers(void *c, NetPeerSlot **arg1, u32 n, u16 d, s32 e5);
extern s32 net_endpoint_broadcast(s32, s32, PalNetSpans *);

/* Sends the pieces spans with a type-10 header to peer peer_index, or to every ready peer when peer_index is
   0xFFFF, deferring some through `net_endpoint_broadcast`. The header is removed from spans afterwards. Returns
   0 or an error code. */
s32 net_peer_group_send(NetPeerGroup *group, u16 peer_index, u16 flags, PalNetSpans *spans) {
    u16 header;
    u32 count;
    s32 deferred;
    s32 result;
    NetPeerSlot *peer;
    u16 i;

    count = 0;
    deferred = 0;
    if (group == NULL) {
        return 2;
    }
    flags |= 0x8000;
    header = net_make_message_header(10, (u16)(spans->total + 2));
    if (spans->count < 8) {
        spans->v[spans->count].data = &header;
        spans->v[spans->count].size = 2;
        spans->total += 2;
        spans->count++;
    }
    if (peer_index == 0xFFFF) {
        peer = group->peers;
        for (i = 0; i < group->capacity; i++, peer++) {
            if (peer->f14 == 0) {
                continue;
            }
            if (peer->uses_broadcast != 0 && !(flags & 0x4000) && group->use_broadcast != 0) {
                deferred = 1;
                continue;
            }
            if ((u32)(peer->state - 3) < 2U) {
                group->send_list[count++] = peer;
            }
        }
        result = net_session_send_to_peers(group, group->send_list, count, flags, (s32)spans);
        if (result != 0 && result != 0xD2F3) {
            return result;
        }
        result = 0;
        if (deferred) {
            result = net_endpoint_broadcast(group->endpoint, flags, spans);
            if (result != 0) {
                return result;
            }
        }
    } else {
        if (peer_index >= group->capacity) {
            return 0xD4E6;
        }
        peer = &group->peers[peer_index];
        if ((u32)(peer->state - 3) < 2U) {
            result = net_session_send_to_peer((PalNetPeerState *)group, (PalNetPeer *)peer, flags, spans);
        } else {
            result = 0xD2F3;
        }
    }
    spans->count--;
    spans->total -= spans->v[spans->count].size;
    return result;
}
