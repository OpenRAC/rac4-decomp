/* cflags: @ee296 -Os -G0 */
/* PAL SCES_532.85 near miss. BYTES 55/312 (18 words differ).
 * First differing words at +0x4, +0x60, +0x64, +0x68.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_01EBA498__pal nonmatching/pal/net/func_01EBA498.c --diff
 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u8 b; } Hdr3;
typedef struct { u8 f0; u8 f1; u8 b; u8 d; } Pkt;
typedef struct { char _p0[0x50]; } Slot_50;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Entry_18;
typedef struct {
    char _p0[0x184];
    Slot_50 *slots;
    Entry_18 *entries;
    char _p188[0x10];
    u16 f19C;
    char _p19E[6];
    u16 f1A4;
} Conn;
extern u16 func_01EB8E98(s32, s32);
extern s32 func_01EBAE58(Conn *, Slot_50 *, u16, IovList *);
extern s32 func_01EBC2E8(Conn *, Entry_18 *, u16, Slot_50 *);

s32 func_01EBA498__pal(Conn *c, s32 arg1, Pkt *arg2) {
    Pkt packet;
    Hdr3 h;
    IovList l;
    u32 idx = arg1 & 0xFFFF;
    u16 n;
    Entry_18 *entries;
    Entry_18 *e;
    Slot_50 *slot;
    s32 *tab;
    u32 i;
    s32 r = 2;

    if (c == 0) {
        return r;
    }
    n = c->f1A4;
    r = 0;
    if (n >= c->f19C) {
        return r;
    }
    entries = c->entries;
    packet = *arg2;
    if (entries == 0) {
        goto fail;
    }
    i = packet.b;
    e = (Entry_18 *)((((i << 1) + i) << 3) + (u32)entries);
    tab = (s32 *)e->f0;
    if (tab[n] == 0) {
        goto fail;
    }
    slot = (Slot_50 *)((char *)c->slots + (((idx << 2) + idx) << 4));
    tab[idx] = (s32)slot;
    e->f10++;
    r = func_01EBC2E8(c, e, n, slot);
    if (r != 0) {
        return r;
    }
    h.f0 = func_01EB8E98(7, 4);
    h.b = packet.b;
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &h;
    l.v[l.count].n = sizeof(h);
    l.total += sizeof(h);
    l.count++;
    r = func_01EBAE58(c, (Slot_50 *)((char *)c->slots + (((idx << 2) + idx) << 4)), 0xF000, &l);
    if (r != 0) {
        return r;
    }
fail:
    return 0;
}
