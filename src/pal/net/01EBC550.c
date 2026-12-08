/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_peers.h"

extern s32 func_01EACCF8(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, void *arg7, u32 arg_sp0);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);

/* Builds a type-0xE packet around the payload written by func_01EACCF8 and sends it to slot idx. */
s32 func_01EBC550(PalNetPeerState *c, s32 arg1, u8 arg2, void *arg3, s32 arg4, void *arg5, u32 arg6, u16 idx) {
    PalNetSpans l;
    u8 buf[0x200];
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
    r = func_01EACCF8(q + 2, 0x1FE, (s32 *)&len, arg4 & 0xFF, arg1, arg2, arg3, arg5, arg6);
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
