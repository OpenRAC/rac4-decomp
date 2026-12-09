/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_peers.h"

extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EACBF0(u8 *arg0, u32 arg1, u32 *arg2, u8 arg3, u16 arg4, u32 arg5);

/* Builds a kind-5 request and queues it on the slot idx of the connection. */
s32 func_01EBC458(PalNetPeerState *c, s32 arg1, u32 arg2, s32 arg3, u16 idx)
{
    PalNetSpans l;
    u8 buf[16];
    u32 len;
    u8 *q;
    s32 r;
    u32 n;

    q = buf;
    len = 0;
    if (c == 0) {
        return 2;
    }
    if (idx >= c->peer_count) {
        return 0xD4E6;
    }
    if (idx == c->f1A4) {
        return 0xD4E6;
    }
    r = func_01EACBF0(q + 2, 5, &len, arg3, arg1, arg2);
    if (r != 0) {
        return r;
    }
    func_01EA9828(q, func_01EB8E98(0xE, (u16)(len + 2)));
    n = len;
    l.count = 0;
    l.v[l.count].data = q;
    l.total = 0;
    l.v[l.count].size = n + 2;
    l.total += n + 2;
    l.count++;
    return func_01EBAE58(c, &c->peers[idx], 0xF000, &l);
}
