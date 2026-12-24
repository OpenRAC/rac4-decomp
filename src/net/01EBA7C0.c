/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u16 f8; } Header;
typedef struct { u8 pad0[0x36]; u16 f36[4]; u8 pad3E[0x50 - 0x3E]; } Slot;
typedef struct { Slot **f0; Slot *f4[3]; u8 pad10[4]; s32 f14; } Entry;
typedef struct Conn {
    u8 pad0[0x184];
    Slot *f184;
    Entry *f188;
    u8 pad18C[0x1EC - 0x18C];
    void (*f1EC)(u16, u8, s32, u8, u16, u8 *, s32, s32);
    u8 pad1F0[0x218 - 0x1F0];
    s32 f218;
} Conn;

extern s32 func_01EA9800(u8 *, u8 *);
extern s32 func_01EA9850(u8 *, u16 *);
extern s32 func_01EBAEE0(void *, Slot **, u32, u16, IovList *);

/* Takes a packet that peer source sent on for another one: passes it to the peers behind this side unless its
 * number is old, then gives its contents to the callback and keeps its number. */
s32 func_01EBA7C0(Conn *c, u16 source, u8 *packet, s32 size) {
    s32 relayed = 1;
    Header h;
    Slot *list[4];
    IovList l;
    u8 flags;
    Entry *entry;
    Slot *slot;
    Slot *target;
    s32 kind;
    s32 n = 0;
    u32 i;
    u16 *last;

    l.count = 0;
    l.total = 0;
    l.v[l.count].p = packet;
    l.v[l.count].n = size;
    l.total += size;
    l.count++;
    func_01EA9850(packet + 2, &h.f2);
    func_01EA9850(packet + 4, &h.f4);
    func_01EA9800(packet + 6, &h.f6);
    kind = h.f6 >> 6;
    h.f6 &= 0x3F;
    func_01EA9800(packet + 7, &flags);
    h.f8 = flags & 0xF;
    flags = (flags & 0xF0) >> 4;
    packet += 8;
    size -= 8;
    if (c->f188 != NULL) {
        entry = &c->f188[h.f6];
        if (entry->f0[source] != &c->f184[source]) {
            return 0;
        }
        if (entry->f14 == relayed) {
            target = (Slot *)(h.f4 * sizeof(Slot) + (s32)c->f184);
            last = (u16 *)(kind * 2 + (s32)target) + 0x1B;
            if ((s16)(*last - h.f2) >= 0) {
                if (*last >= 0x7FFF || (s16)h.f2 >= 0) {
                    return 0;
                }
                *last = h.f2;
            }
            for (i = 0; i < 3; i++) {
                slot = entry->f4[i];
                if (slot != &c->f184[source] && slot != &c->f184[h.f4] && slot != NULL) {
                    list[n++] = slot;
                }
            }
            if (n != 0) {
                func_01EBAEE0(c, list, n, h.f8, &l);
            }
        }
        c->f1EC(h.f4, h.f6, kind, flags, h.f2, packet, size, c->f218);
        c->f184[h.f4].f36[kind] = h.f2;
    }
    return 0;
}
