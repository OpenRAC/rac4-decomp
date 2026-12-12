/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/net_peers.h"

extern s32 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBAE58(PalNetPeerState *state, PalNetPeer *peer, u16 key, PalNetSpans *spans);

typedef struct { u16 f0; u8 f2; } Hdr4;

// Sends a 4-byte type-2 header (with the state's byte at 0x1B8) to peer idx; 0xD4E6 when idx is out of range.
s32 func_01EBB030(PalNetPeerState *c, u16 idx) {
    Hdr4 h;
    PalNetSpans l;
    if (idx >= c->peer_count) {
        return 0xD4E6;
    }
    h.f0 = func_01EB8E98(2, 4);
    h.f2 = ((u8 *)c)[0x1B8];
    l.count = 0;
    l.v[l.count].data = &h;
    l.total = 0;
    l.v[l.count].size = sizeof(h);
    l.total += sizeof(h);
    l.count++;
    return func_01EBAE58(c, &c->peers[idx], 0xF000, &l);
}
