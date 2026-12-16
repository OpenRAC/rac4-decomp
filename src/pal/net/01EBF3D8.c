/* cflags: @ee296 -O2 -G0 */
/* Network poll: runs the per-peer state machine, notifies peers, frees a dead peer and delivers queued datagrams. */
#include "common.h"

typedef struct { u8 b0; u8 b1; } U2;
typedef struct { u8 b[8]; } A8;
typedef struct { s32 f0; s32 f4; } Type2;
typedef struct { u16 f0; u16 f2; u16 f4; } Buf6;
typedef struct { A8 a; s32 port; } Addr;

typedef struct Node {
    s32 f0;
    struct Node *f4;
    u8 data[1];
} Node;

typedef struct {
    u8 _p0[0xC];
    void *head;
} Queue;

struct Net;

typedef struct Peer {
    s32 f0;
    s32 f4;
    Type2 f8;
    s32 f10;
    s32 f14[4];
    Queue f24;
    s32 f34[2];
    s32 f3C[2];
    u32 f44;
    u8 _p48[0x5E - 0x48];
    u16 f5E;
    u8 _p60[0x68 - 0x60];
    u16 f68;
    u8 _p6A[0x70 - 0x6A];
    s32 f70;
    s32 f74;
    u8 _p78[0x7C - 0x78];
    void (*f7C)(struct Net *, struct Peer *, u8 *, u16, s32, u32, s32);
    void (*f80)(struct Net *, struct Peer *, s32, s32, s32);
    s32 f84;
    s32 f88;
    struct Peer *f8C;
} Peer;

typedef struct Net {
    u8 *f0;
    u8 _p4[0xC - 0x4];
    Peer *fC;
    void *f10;
    u8 _p14[0x2C - 0x14];
    Queue f2C;
    u8 _p3C[0x44 - 0x3C];
    s32 f44;
    u8 _p48[0x4C - 0x48];
    s32 f4C[2];
    s32 f54;
    u8 _p58[0x70 - 0x58];
    u32 f70;
    u8 _p74[0x84 - 0x74];
    s32 f84;
    u8 _p88[0xA0 - 0x88];
    void (*fA0)(struct Net *, A8, s32, u8 *, u16, s32);
    u8 _pA4[0xAC - 0xA4];
    s32 fAC;
} Net;

typedef struct Type1 {
    u8 pad0[0x50];
    void (*f50)(s32, s32);
} Type1;

extern Type1 *D_00168220;
extern void *memcpy(void *, const void *, unsigned int);
extern s32 func_0011A518(void *, s32, s32);
extern s32 func_01EC28B8(void *);
extern s32 func_01EAB2A0__pal(void *, u32 *);
extern s32 func_01EC0490(Net *);
extern s32 func_01EAB270(void *);
extern s32 func_01EA7538(void);
extern s32 func_01EC0580(Net *);
extern s32 func_01EBFED0(Net *, Peer *);
extern void func_01EB6250(s32 *);
extern void func_01EB61E0(Queue *);
extern s32 func_01EA95C0(s32 *);
extern s32 func_01EA7830(u8 *, Type2, s32, s32, s32, s32 *);
extern s32 func_01EAB288(void *);
extern u16 func_01EBD5C8(u8 *);
extern s32 func_01EB6428__pal(Queue *, void *);
extern void func_01EBF978(Net *, Peer *);

static inline void hdr_read(u8 *d, u16 *flags, u16 *hl, u16 *len) {
    ((U2 *)flags)->b0 = ((U2 *)d)->b0;
    ((U2 *)flags)->b1 = ((U2 *)d)->b1;
    *flags &= 0xF800;
    if (*flags & 0x6000) {
        *hl = 4;
    } else {
        *hl = 2;
    }
    ((U2 *)len)->b0 = ((U2 *)d)->b0;
    ((U2 *)len)->b1 = ((U2 *)d)->b1;
    *len &= 0x7FF;
}

s32 func_01EBF3D8__pal(Net *n) {
    Buf6 buf;
    u16 flags1;
    u16 hl1;
    u16 len1;
    u16 flags2;
    u16 hl2;
    u16 len2;
    u32 elapsed;
    s32 cnt;
    u32 tag;
    Peer *p;
    Peer *dead;
    Node *node;
    Node *done;
    u8 *payload;
    u8 *d;
    Addr *ad;
    s32 notify;
    s32 event;
    s32 ok;
    s32 r;

    event = -1;
    dead = 0;
    len1 = 0;
    tag = 0;
    cnt = 0;
    if (n == 0) {
        return 0xD2F2;
    }
    if (n->f10 != 0) {
        func_01EC28B8(n->f10);
    }
    if (n->f84 != 0) {
        return 0;
    }
    if (n->f44 != 0) {
        func_01EAB2A0__pal(n->f4C, &elapsed);
        if (elapsed >= n->f70 || n->f54 != 0) {
            r = func_01EC0490(n);
            if (r != 0) {
                return r;
            }
            func_01EAB270(n->f4C);
            n->f54 = 0;
        }
    }
    func_01EA7538();
    r = func_01EC0580(n);
    if (r != 0) {
        return r;
    }
    p = n->fC;
    while (p != 0) {
        if (p->f0 != 0) {
            r = func_01EBFED0(n, p);
            if (r != 0) {
                return r;
            }
        }
        notify = 0;
        switch (p->f0) {
        case 0:
        case 1:
        case 11:
            break;
        case 2:
            notify = 1;
            event = 3;
            break;
        case 3:
            func_01EB6250(p->f14);
            notify = 1;
            event = 2;
            break;
        case 4:
            notify = 1;
            event = 4;
            break;
        case 5:
            func_01EAB2A0__pal(p->f34, &elapsed);
            if (elapsed != 0) {
                func_01EB61E0((Queue *)p->f14);
                func_01EB61E0(&p->f24);
                func_01EA95C0(&p->f84);
                if (D_00168220 != 0) {
                    D_00168220->f50(-1, p->f74);
                }
                dead = p;
            }
            break;
        case 6:
            func_01EAB2A0__pal(p->f34, &elapsed);
            if (elapsed > 2000) {
                p->f0 = 5;
            }
            break;
        case 7:
            p->f0 = 5;
            notify = 1;
            event = 5;
            break;
        case 8:
            notify = 1;
            event = 0;
            break;
        case 9:
        case 10:
            func_01EAB2A0__pal(p->f34, &elapsed);
            if (elapsed > 30000) {
                p->f0 = 3;
            }
            break;
        case 12:
            p->f0 = 0xD;
            notify = 1;
            event = 1;
            break;
        case 13:
            func_01EAB2A0__pal(p->f3C, &elapsed);
            if (elapsed > 2000) {
                func_0011A518(&buf, 0, 6);
                buf.f0 |= p->f5E & 0x3FF;
                func_01EA7830(n->f0, p->f8, p->f10, (s32)&buf, 6, &cnt);
                func_01EAB288(p->f3C);
            }
            func_01EAB2A0__pal(p->f34, &elapsed);
            if (p->f44 < elapsed) {
                p->f0 = 3;
                break;
            }
            node = &p->f24 ? p->f24.head : 0;
            while (node != 0) {
                done = 0;
                if (node->f0 != 0) {
                    len1 = 0;
                    d = node ? node->data : 0;
                    ok = 0;
                    if (*(u16 *)d & 0x4000) {
                        if (func_01EBD5C8(d) == p->f68 + 1) {
                            ok = 1;
                            p->f68 = func_01EBD5C8(d);
                            if (p->f68 == 0xFFFF) {
                                p->f68 = 0;
                            }
                        }
                    } else {
                        ok = 1;
                    }
                    if (ok) {
                        hdr_read(d, &flags1, &hl1, &len1);
                        payload = d + hl1;
                        memcpy(&tag, payload + len1, 4);
                        if (p->f7C != 0) {
                            p->f7C(n, p, payload, len1, p->f70, tag, p->f88);
                        }
                        done = node;
                    }
                }
                node = node->f4;
                if (done != 0) {
                    func_01EB6428__pal(&p->f24, done);
                }
            }
            break;
        }
        if (notify) {
            if (p->f80 != 0) {
                p->f80(n, p, event, p->f4, p->f88);
            } else {
                p->f0 = 5;
            }
        }
        p = p->f8C;
        if (dead != 0) {
            func_01EBF978(n, dead);
            func_0011A518(dead, 0, 0x90);
        }
    }
    node = &n->f2C ? n->f2C.head : 0;
    while (node != 0) {
        done = 0;
        if (node != 0 && node->f0 != 0) {
            d = node->data + sizeof(Addr);
            len2 = 0;
            ad = (Addr *)node->data;
            hdr_read(d, &flags2, &hl2, &len2);
            done = node;
            n->fA0(n, ad->a, ad->port, d + hl2, len2, n->fAC);
        }
        node = node ? node->f4 : 0;
        if (done != 0) {
            func_01EB6428__pal(&n->f2C, done);
        }
    }
    return 0;
}
