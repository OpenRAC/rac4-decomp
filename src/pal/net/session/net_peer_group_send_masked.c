/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct { void *p; s32 n; } NetSpan;
typedef struct { NetSpan v[8]; s32 total; s32 count; } NetSpanList;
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
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peers(NetPeerGroup *, NetPeerSlot **, u32, u16, NetSpanList *);
extern s32 net_endpoint_broadcast(s32, s32, NetSpanList *);

/* Sends the pieces spans with a type-10 header to the peers from start up to end whose bit is set in
   mask. Returns 0 or an error code, 2 on bad arguments. */
s32 net_peer_group_send_masked(NetPeerGroup *group, u16 start, u16 end, u8 *mask, u16 flags, NetSpanList *spans) {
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
    if (mask == NULL) {
        return 2;
    }
    if (group->capacity < end) {
        return 2;
    }
    flags |= 0x8000;
    header = net_make_message_header(10, (u16)(spans->total + 2));
    if (spans->count < 8) {
        spans->v[spans->count].p = &header;
        spans->v[spans->count].n = 2;
        spans->total += 2;
        spans->count++;
    }
    for (i = start; i < end; i++) {
        if ((mask[i >> 3] >> (i & 7)) & 1) {
            peer = &group->peers[i];
            if (peer->uses_broadcast != 0 && !(flags & 0x4000) && group->use_broadcast != 0) {
                deferred = 1;
                continue;
            }
            if ((u32)(peer->state - 3) < 2U) {
                group->send_list[count++] = peer;
            }
        }
    }
    result = net_session_send_to_peers(group, group->send_list, count, flags, spans);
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
    spans->count--;
    spans->total -= spans->v[spans->count].n;
    return result;
}
