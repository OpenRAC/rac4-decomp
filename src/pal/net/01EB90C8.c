/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;

typedef struct {
    s32 f0;
    u8 _p4[0x34 - 0x4];
    u16 f34;
    u8 _p36[0x50 - 0x36];
} Slot;

typedef struct {
    s32 f0;
    u8 _p4[0x184 - 0x4];
    Slot *f184;
    u8 _p188[0x19C - 0x188];
    u16 f19C;
    u16 _p19E;
    u16 _p1A0;
    u16 f1A2;
    u16 f1A4;
    u8 _p1A6[0x1E0 - 0x1A6];
    u16 f1E0;
    u8 _p1E2[0x210 - 0x1E2];
    void (*f210)(s32, u16);
    u8 _p214[0x218 - 0x214];
    s32 f218;
} Conn;

extern s32 *D_00168220;

extern s32 func_01EB8E98(s32, s32);
extern s32 func_01EA9828(u8 *, s32);
extern s32 func_01EA9888(u8 *, u32);
extern s32 func_01EABC10(u32 *);
extern s32 func_01EBAE58(void *, void *, u16, IovList *);
extern s32 func_01EBB030(void *, s32);
extern s32 func_01EBCFD8(void *, u16, u16);

/* Moves the slot of peer idx on (2 -> 3, 1 -> 4). When this side is the host, links the
   new peer with every connected one, then reports the join and sends the clock. */
void func_01EB90C8__pal(Conn *c, Slot *slot, u16 idx)
{
    IovList l;
    u8 join[0x42];
    u8 clock[0xA];
    u32 now;
    u8 *p;
    u16 host = c->f1A4;
    u16 self = c->f1A2;
    Slot *s;
    u16 i;
    s32 *tbl;

    if (slot->f0 == 2) {
        slot->f0 = 3;
        if (self == host) {
            if (slot->f34 == 0) {
                slot->f34 = ++c->f1E0;
            }
            if (func_01EBCFD8(c, self, idx) != 0) {
                return;
            }
            s = c->f184;
            for (i = 0; i < c->f19C; i++) {
                if (s->f0 == 3 && i != idx && i != host) {
                    if (func_01EBCFD8(c, i, idx) != 0) {
                        return;
                    }
                    if (func_01EBCFD8(c, idx, i) != 0) {
                        return;
                    }
                }
                s++;
            }
            if (func_01EBCFD8(c, idx, idx) != 0) {
                return;
            }
            tbl = D_00168220;
            if (tbl != NULL) {
                *(u16 *)join = func_01EB8E98(0x11, 0x42);
                ((void (*)(s32, s32, u8 *))tbl[0x28 / 4])(-1, 0, join + 2);
                l.count = 0;
                l.total = 0;
                l.v[l.count].p = join;
                l.v[l.count].n = 0x42;
                l.total += 0x42;
                l.count++;
                if (func_01EBAE58(c, slot, 0xF000, &l) != 0) {
                    return;
                }
            }
        }
    } else if (slot->f0 == 1) {
        slot->f0 = 4;
    } else {
        return;
    }
    if (func_01EBB030(c, idx) != 0) {
        return;
    }
    if (c->f210 != NULL) {
        c->f210(c->f218, idx);
    }
    if (host != self) {
        return;
    }
    /* Clock message: u16 header, then two u32 fields at offsets 2 and 6. */
    p = clock;
    func_01EA9888(p + 2, 0);
    p += 6;
    func_01EABC10(&now);
    func_01EA9888(p, now);
    func_01EA9828(clock, func_01EB8E98(0xF, 0xA));
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = clock;
    l.v[l.count].n = 0xA;
    l.total += 0xA;
    l.count++;
    func_01EBAE58(c, &c->f184[idx], 0xF000, &l);
}
