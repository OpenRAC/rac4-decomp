/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"

typedef struct { u16 f0; u16 x; u16 idx; } Hdr6;
s32 func_01EBB618(PalNetPeerState *c, u16 x, u16 idx) {
    PalNetSpans l;
    Hdr6 h;
    if (c == 0) {
        return 2;
    }
    h.f0 = func_01EB8E98(13, 6);
    h.x = x;
    l.count = 0;
    h.idx = idx;
    l.v[l.count].data = &h;
    l.total = 0;
    l.v[l.count].size = sizeof(h);
    l.total += sizeof(h);
    l.count++;
    return func_01EBAE58(c, &c->peers[c->f1A2], 0xF000, &l);
}
