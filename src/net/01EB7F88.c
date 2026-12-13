/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/net_peers.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u8 pad1C[0x50 - 0x1C]; } Item_50;
typedef struct {
    s32 f0;
    u8 pad4[0x184 - 4];
    Item_50 *f184;
    u8 pad188[0x190 - 0x188];
    Item_50 **f190;
    u8 pad194[0x19C - 0x194];
    u16 f19C;
    u8 pad19E[0x1BC - 0x19E];
    s32 f1BC;
} Ctx_1C0;
extern s32 func_01EBAEE0(void *c, Item_50 **arg1, u32 n, u16 d, s32 e5);
extern s32 func_01EBEE20(s32, s32, PalNetSpans *);

// Pushes a 2-byte header on l, sends it to record idx (or to every eligible record when idx is 0xFFFF), then pops the header.
s32 func_01EB7F88(Ctx_1C0 *c, u16 idx, u16 flags, PalNetSpans *l) {
    u16 msg;
    u32 n;
    s32 deferred;
    s32 r;
    Item_50 *s;
    u16 i;

    n = 0;
    deferred = 0;
    if (c == NULL) {
        return 2;
    }
    flags |= 0x8000;
    msg = func_01EB8E98(10, (u16)(l->total + 2));
    if (l->count < 8) {
        l->v[l->count].data = &msg;
        l->v[l->count].size = 2;
        l->total += 2;
        l->count++;
    }
    if (idx == 0xFFFF) {
        s = c->f184;
        for (i = 0; i < c->f19C; i++, s++) {
            if (s->f14 == 0) {
                continue;
            }
            if (s->f18 != 0 && !(flags & 0x4000) && c->f1BC != 0) {
                deferred = 1;
                continue;
            }
            if ((u32)(s->f0 - 3) < 2U) {
                c->f190[n++] = s;
            }
        }
        r = func_01EBAEE0(c, c->f190, n, flags, (s32)l);
        if (r != 0 && r != 0xD2F3) {
            return r;
        }
        r = 0;
        if (deferred) {
            r = func_01EBEE20(c->f0, flags, l);
            if (r != 0) {
                return r;
            }
        }
    } else {
        if (idx >= c->f19C) {
            return 0xD4E6;
        }
        s = &c->f184[idx];
        if ((u32)(s->f0 - 3) < 2U) {
            r = func_01EBAE58((PalNetPeerState *)c, (PalNetPeer *)s, flags, l);
        } else {
            r = 0xD2F3;
        }
    }
    l->count--;
    l->total -= l->v[l->count].size;
    return r;
}
