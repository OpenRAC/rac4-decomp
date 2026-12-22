/* cflags: @ee296 -O2 -G0 */
/* The two callers only match when the halfword read is compiled in the same file. */
#include "common.h"

// Read the big-endian halfword at offset 2 of the record behind a0.
u16 func_01EBD5C8(u8 *a0) {
    u8 buf[2];

    buf[0] = a0[2];
    buf[1] = a0[3];
    return *(u16 *)buf;
}

typedef struct {
    u8 pad0[4];
    s32 mode;
} NetCtx;

typedef struct {
    u32 state;
    u8 pad4[0x10 - 4];
    s32 peer;
    struct {
        u8 pad0[0xC];
        s32 link;
    } lk;
    u8 pad24[0x5E - 0x24];
    u16 id;
    s32 seq;
    u8 pad64[0x68 - 0x64];
    u16 sum;
    u8 pad6A[0x74 - 0x6A];
    s32 key;
} NetConn;

typedef struct {
    u8 pad0[0x2C];
    s32 (*f2C)(s32, s32, void *);
    u8 pad30[0x34 - 0x30];
    s32 (*f34)(s32, s32, void *);
} NetOps;

typedef union {
    u8 b[2];
    u16 v;
} Half;

extern NetOps *D_001681A0[];
extern s32 D_00169530;

extern void *func_0011A370(void *, void *, s32);
extern void func_01EC1D40(NetCtx *, NetConn *);
extern s32 func_01EC1DB8(NetCtx *, NetConn *, u8 *);
extern s32 func_01EC0DB8(NetCtx *, NetConn *);

s32 func_01EC0A78(NetCtx *ctx, NetConn *c, u16 *hdr, u8 *pkt, s32 peer) {
    u8 buf[0x50];
    struct {
        Half w;
        u16 hl;
        Half len;
    } h;
    s32 r;
    s32 k;
    s32 lnk;
    u8 *p;
    u8 b0;
    u8 b1;

    if ((*hdr & 0x3FF) == 0) {
        return 0;
    }
    h.w.b[0] = pkt[0];
    h.w.b[1] = pkt[1];
    h.w.v &= 0xF800;
    if (h.w.v & 0x6000) {
        h.hl = 4;
    } else {
        h.hl = 2;
    }
    p = pkt + h.hl;
    h.len.b[0] = pkt[0];
    h.len.b[1] = pkt[1];
    h.len.v &= 0x7FF;
    if (h.len.v >= 0x4B) {
        return 0xD2F5;
    }
    func_0011A370(buf, p, h.len.v);
    if (c->id == 0 && (u32)(c->state - 9) < 2) {
        c->sum = func_01EBD5C8(pkt);
        c->seq = *(u16 *)(buf + 8);
        c->id = *hdr & 0x3FF;
        if (&c->lk == NULL) {
            lnk = 0;
        } else {
            lnk = c->lk.link;
        }
        if (lnk == 0) {
            c->state = 7;
            func_01EC1D40(ctx, c);
            return 0xD2F7;
        }
    }
    if (c->state == 8) {
        return 0;
    }
    if (c->id == 0 || c->sum == 0) {
        c->sum = func_01EBD5C8(pkt);
        c->seq = *(u16 *)(buf + 8);
        c->id = *hdr & 0x3FF;
        if (peer != c->peer && D_00169530 != 0) {
            c->peer = peer;
        }
    }
    switch (c->state) {
    case 9:
    case 10:
        if (buf[4] >= 3 || buf[5] != 0) {
            c->state = 1;
            func_01EC1D40(ctx, c);
            return 0xD307;
        }
    case 12:
    case 13:
        if (c->sum == 0) {
            c->sum = func_01EBD5C8(pkt);
            c->seq = *(u16 *)(buf + 8);
        }
        if ((ctx->mode != 1 && h.len.v == 0x4A) || (ctx->mode == 1 && h.len.v == 0xA)) {
            return 0;
        }
        break;
    default:
        c->state = 2;
        func_01EC1D40(ctx, c);
        return 0;
    }
    if (h.len.v == 0x4A) {
        k = D_001681A0[0]->f34(-1, c->key, buf + 10);
        if (k == 0) {
            c->sum = func_01EBD5C8(pkt);
            if ((r = func_01EC1DB8(ctx, c, pkt)) == 0) {
                goto zero;
            }
            return r;
        } else if (k > 0) {
            D_001681A0[0]->f2C(-1, c->key, buf + 10);
            c->sum = func_01EBD5C8(pkt);
            if ((r = func_01EC0DB8(ctx, c)) == 0) {
                goto zero;
            }
            return r;
        }
        return 0;
    }
    if ((r = func_01EC1DB8(ctx, c, pkt)) == 0) {
        goto zero;
    }
    return r;
zero:
    return 0;
}

typedef struct Pend_EC1DF8 Pend_EC1DF8;
struct Pend_EC1DF8 {
    s32 used;
    Pend_EC1DF8 *next;
    u8 pkt[0x10];
};

typedef struct {
    u8 pad0[0xC];
    Pend_EC1DF8 *head;
} List_EC1DF8;

typedef struct {
    s32 open;
    u8 pad4[0x20];
    List_EC1DF8 pend;
    u8 pad34[0x32];
    u16 rxSeq;
    u16 ackSeq;
} Conn_EC1DF8;

s32 func_01EC1DF8(Conn_EC1DF8 *c, u8 *pkt, s32 *dup) {
    u16 h;
    u16 h2;
    u16 seq;
    u16 last;
    Pend_EC1DF8 *p;
    s32 ret;
    u8 *q;
    struct { u16 v; } rx;

    ret = 2;
    *dup = 0;
    if (c != 0) {
        ((u8 *)&h)[0] = pkt[0];
        ((u8 *)&h)[1] = pkt[1];
        h &= 0xF800;
        if (c->open != 0) {
            if (h & 0x4000) {
                seq = func_01EBD5C8(pkt);
                if (c->ackSeq >= 0x7FFF) {
                    if (c->ackSeq - 0x7FFF >= seq || c->ackSeq < seq) {
                        goto search;
                    }
                } else if (c->ackSeq < seq && c->ackSeq + 0x7FFF >= seq) {
                    goto search;
                }
                *dup = 1;
                return 0;
            search:
                if (&c->pend == 0) {
                    p = 0;
                } else {
                    p = c->pend.head;
                }
                for (; p != 0; p = p->next) {
                    if (p->used == 0) {
                        continue;
                    }
                    q = p->pkt;
                    ((u8 *)&h2)[0] = q[0];
                    ((u8 *)&h2)[1] = q[1];
                    h2 &= 0xF800;
                    if ((h & 0x4000) && (h2 & 0x4000) && seq == func_01EBD5C8(q)) {
                        *dup = 1;
                        break;
                    }
                }
            } else if (h & 0x2000) {
                seq = func_01EBD5C8(pkt);
                rx.v = c->rxSeq;
                if ((s16)(rx.v - seq) >= 0) {
                    *dup = 1;
                    if ((u16)rx.v < 0x7FFF && (s16)func_01EBD5C8(pkt) < 0) {
                        last = func_01EBD5C8(pkt);
                        *dup = 0;
                        c->rxSeq = last;
                    }
                }
            }
        }
        ret = 0;
    }
    return ret;
}
