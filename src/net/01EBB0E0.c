/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    u8 padC[0x14];
    s32 f20;
    u8 pad24[0x10];
    u16 f34;
    u8 pad36[0x1A];
} Slot;

typedef struct {
    Slot **f0;
    u8 pad4[0xC];
    s32 f10;
    s32 f14;
} Query;

typedef struct {
    void *f0;
    u8 pad4[0x180];
    Slot *slots;
    Query *f188;
    u8 pad18C[0x10];
    u16 f19C;
    u16 f19E;
    u16 f1A0;
    u16 f1A2;
    u8 pad1A4[0x20];
    s32 f1C4;
    u8 pad1C8[0x10];
    u32 f1D8;
    u8 pad1DC[4];
    u16 f1E0;
    u16 f1E2;
    s32 f1E4;
    u8 pad1E8[8];
    void (*f1F0)(s32, s32, s32, void *);
    u8 pad1F4[4];
    void (*f1F8)(s32, void *);
    void (*f1FC)(s32, s32, void *);
    u8 pad200[8];
    void (*f208)(void *, s32, s32, s32, s32, s32, s32, s32, s32);
    u8 pad20C[8];
    void (*f214)(s32, s32, void *);
    void *f218;
} Conn;

extern void func_01EB7DB8(Conn *);
/* Packs a message's type and length into its header; it reads nothing but its arguments. */
extern s32 func_01EB8E98(s32, s32) __attribute__((pure));
extern u16 func_01EB9820(Conn *, void *);
extern void func_01EB9880(Conn *, s32 *, u16 *);
extern s32 func_01EBAEE0(Conn *, void *, u32, u16, IovList *);
extern s32 func_01EBB550(Conn *, u16 *);
extern s32 func_01EBB778(s32, Conn *, s32, u16, u16);
extern s32 func_01EBB818(Conn *, u16, u16);
extern s32 func_01EBC2E8(Conn *, Query *, u16);
extern s32 func_01EBCEE0(Conn *);
extern void func_01EBD390(Conn *, Slot *);
extern void func_01EBE4D8(void *, void *);

/* Ends the session: the link itself is lost. */
static __inline__ s32 lost(Conn *c) {
    func_01EB7DB8(c);
    if (c->f1F0 != NULL) {
        c->f1F0(0xFFFE, 0, 0xD4E5, c->f218);
    }
    return 0xD4E5;
}

/* Handles the loss of a peer: drops its queries and links, tells the owner, lets another peer take over, and ends the session when the link itself is lost. */
s32 func_01EBB0E0(Conn *c, void *peer, s32 type) {
    u16 slot = 0xFFFE;
    u16 index = 0xFFFE;
    u16 next = 0xFFFE;
    s32 status = 0;
    Slot *s;
    s32 r;
    u32 i;

    func_01EB9880(c, &status, &index);
    slot = func_01EB9820(c, peer);
    if (slot == 0xFFFE) {
        func_01EBE4D8(c->f0, peer);
        if (status == 7 || status == 0) {
            return lost(c);
        }
        return 0;
    }
    s = &c->slots[slot];
    if (c->f188 != NULL) {
        for (i = 0; i < c->f1D8; i++) {
            Query *q = &c->f188[i];

            if (s == q->f0[slot]) {
                q->f0[slot] = NULL;
                q->f10--;
                r = func_01EBC2E8(c, q, index);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    if (s->f4 != NULL) {
        func_01EBE4D8(c->f0, s->f4);
        s->f4 = NULL;
    }
    if (s->f8 != NULL) {
        func_01EBE4D8(c->f0, s->f8);
        s->f8 = NULL;
    }
    if (status == 7 && index != 0xFFFE) {
        if (slot != c->f1A2) {
            s->f0 = 5;
            return 0;
        }
        return lost(c);
    }
    if (status == 0 || status == 7) {
        return lost(c);
    }
    c->f1FC(slot, 1, c->f218);
    if ((u32)(s->f0 - 3) < 2U) {
        c->f19E--;
        if (c->f1E2 >= s->f34 && c->f1C4 == 0 && s->f20 == 0) {
            if (--c->f1A0 == 0) {
                c->f214(1, 1, c->f218);
                c->f1C4 = 1;
                for (i = 0; i < c->f19C; i++) {
                    c->slots[i].f20 = 0;
                }
            }
        }
    }
    if (s->f0 == 4) {
        func_01EBB550(c, &next);
    }
    if (c->f1E4 != 0) {
        func_01EBB778(type, c, status, index, slot);
    } else {
        func_01EBB818(c, index, slot);
    }
    func_01EBD390(c, s);
    if (next != 0xFFFE) {
        c->f1F8(next, c->f218);
        if (c->f1C4 != 0) {
            IovList l;
            u16 msg;

            c->f1C4 = 0;
            c->f1E2 = c->f1E0;
            c->f1A0 += c->f19E;
            msg = func_01EB8E98(0x10, 2);
            l.count = 0;
            l.total = 0;
            l.v[l.count].p = &msg;
            l.v[l.count].n = sizeof(msg);
            l.total += sizeof(msg);
            l.count++;
            r = func_01EBAEE0(c, NULL, 0, 0xF000, &l);
            if (r != 0 && r != 0xD2F3) {
                return r;
            }
            if (c->f1A0 == 0) {
                c->f214(1, 1, c->f218);
                c->f1C4 = 1;
                for (i = 0; i < c->f19C; i++) {
                    c->slots[i].f20 = 0;
                }
            }
        }
        if (next == index) {
            func_01EBCEE0(c);
        }
    }
    if (c->f208 != NULL) {
        c->f208(c->f218, slot, 0, 0, 0, 0, 0, 0, 0xF);
    }
    return 0;
}
