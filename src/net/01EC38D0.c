/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 open;
    u8 pad8[0x44];
    s32 sent;
    s32 recv;
    u8 stats0[0x18];
    u8 stats1[0x18];
} Link_1EC38D0;

typedef struct {
    u8 pad0[4];
    s32 mode;
    s32 type;
    u8 padC[0x88];
    Link_1EC38D0 *links[2];
    void *dst;
} Conn_1EC38D0;

extern s32 func_01EC3460();
extern void func_01EC3498(void);
extern Conn_1EC38D0 *func_01EC5280(s32);
extern s32 func_01EC5618(void *, s32, s32, void *, u32, s32);
extern void func_01EA9828(u8 *, u16);
extern void *func_0011A370(void *, void *, u32);
extern void func_01EA71C8(void *, u32 *);
extern s32 func_01EA7D48(s32);

s32 func_01EC38D0(s32 id, s32 to, s32 flags, void *data, u32 len, s32 reliable) {
    Conn_1EC38D0 *c;
    Link_1EC38D0 *pr;
    void *dst;
    s32 mode;
    s32 ret;
    s32 r = func_01EC3460();

    if (r != 0) {
        return r;
    }
    if (data == 0 || len > 0x200) {
        ret = 2;
    } else {
        ret = 2;
        c = func_01EC5280(id);
        if (c != 0) {
            ret = 0xCB2D;
            if (c->type == 8) {
                dst = c->dst;
                pr = c->links[1];
                if (c->mode == 1 && pr != 0 && pr->open != 0 && !(flags & 0x50)) {
                    dst = pr;
                }
                if (to == 0xFFFE) {
                    mode = 2;
                } else if (to == 0xFFFF) {
                    mode = 0xB;
                } else {
                    mode = 3;
                }
                if (reliable != 0 && (u32)(mode - 2) < 2) {
                    mode += 0x30;
                }
                ret = func_01EC5618(dst, mode, to, data, len, flags);
            }
        }
    }
    func_01EC3498();
    return ret;
}

s32 func_01EC39F0(s32 id, u32 tag, u32 bits, void *data, s32 flags, void *data2, u32 len2, s32 reliable) {
    u8 buf[0x290];
    s32 mode;
    void *dst;
    Conn_1EC38D0 *c;
    Link_1EC38D0 *pr;
    u8 *p;
    u32 n;
    u32 total;
    u32 hdr;
    s32 ret;
    s32 r = func_01EC3460();

    if (r != 0) {
        return r;
    }
    if (data == 0 || data2 == 0 || len2 > 0x200 || bits < tag) {
        ret = 2;
    } else {
        n = (u8)(((bits - tag) >> 3) + 1);
        ret = 2;
        c = func_01EC5280(id);
        if (c != 0) {
            ret = 0xCB2D;
            if (c->type == 8) {
                p = buf;
                dst = c->dst;
                pr = c->links[1];
                if (c->mode == 1 && pr != 0 && pr->open != 0 && !(flags & 0x50)) {
                    dst = pr;
                }
                mode = 4;
                hdr = n | 0x80;
                if (tag == 0) {
                    hdr = n;
                }
                *p++ = hdr;
                total = 1;
                if (tag != 0) {
                    func_01EA9828(p, tag);
                    p += 2;
                    total = 3;
                }
                func_0011A370(p, data, n);
                p += n;
                total += n;
                func_0011A370(p, data2, len2);
                total += len2;
                if (reliable != 0) {
                    mode = 0x34;
                }
                ret = func_01EC5618(dst, mode, 0xFFFF, buf, total, flags);
            }
        }
    }
    func_01EC3498();
    return ret;
}

s32 func_01EC3BA8(s32 id, u32 *sentOut, u32 *recvOut, u32 *sentPct, u32 *recvPct) {
    u32 gotSent;
    u32 gotRecv;
    s32 ret = 0;
    s32 r = func_01EC3460();
    u32 recvSum;
    Conn_1EC38D0 *c;
    Link_1EC38D0 *l;
    u32 i;
    u32 sentMax;
    u32 sentSum;
    u32 recvMax;
    u32 pct;

    if (r != 0) {
        return r;
    }
    c = func_01EC5280(id);
    sentMax = 0;
    sentSum = 0;
    recvSum = 0;
    recvMax = 0;
    if (c == 0) {
        ret = 2;
    } else {
        for (i = 0; i < 2; i++) {
            l = c->links[i];
            if (l != 0) {
                gotSent = 0;
                gotRecv = 0;
                func_01EA71C8(l->stats1, &gotSent);
                sentSum += gotSent;
                sentMax += l->sent;
                func_01EA71C8(l->stats0, &gotRecv);
                recvMax += l->recv;
                recvSum += gotRecv;
            }
        }
        *sentOut = sentSum;
        *recvOut = recvSum;
        if (sentMax != 0) {
            pct = sentSum * 100 / sentMax;
            *sentPct = pct;
            if (pct > 100) {
                *sentPct = 100;
            }
        } else {
            *sentPct = 0;
            ret = 0xCB20;
        }
        if (recvMax != 0) {
            pct = recvSum * 100 / recvMax;
            *recvPct = pct;
            if (pct > 100) {
                *recvPct = 100;
            }
        } else {
            *recvPct = 0;
            ret = 0xCB20;
        }
    }
    func_01EC3498();
    return ret;
}

s32 func_01EC3D50(s32 id) {
    s32 ret;

    s32 x;

    ret = func_01EC3460();
    if (ret != 0) {
        return ret;
    }
    x = func_01EA7D48(id);
    func_01EC3498();
    return x;
}
